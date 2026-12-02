"""Gemini client (REST, Vertex AI or API key) with cost tracking and retries.

By default (USE_VERTEX=1 or no GEMINI_API_KEY), calls Vertex AI using the Cloud Run
service account credentials at GOOGLE_CLOUD_LOCATION (default global).
Set USE_VERTEX=0 with GEMINI_API_KEY to call the Gemini Developer API instead.
Set MODEL=mock to run the whole pipeline offline (tests/mock_answers.json).
"""
import json
import os
import random
import threading
import time

import requests

API = 'https://generativelanguage.googleapis.com/v1beta/models/%s:generateContent'
VERTEX_GLOBAL = 'https://aiplatform.googleapis.com/v1beta1/projects/%s/locations/global/publishers/google/models/%s:generateContent'
VERTEX_REGIONAL = 'https://%s-aiplatform.googleapis.com/v1beta1/projects/%s/locations/%s/publishers/google/models/%s:generateContent'
# Standard (non-batch) USD per million tokens, from Google's launch posts (checked 2026-12-02).
# Carbon's intro $2/$10 ended 2026-11-30; Argon is assumed to have moved with it. Override with env vars.
PRICES = {'gemini-4-hydrogen': (1.5, 7.5), 'gemini-4-neon': (3, 15),
          'gemini-4-argon': (4, 20), 'gemini-4-carbon': (4, 20)}


class BudgetExceeded(Exception):
    pass


class Model:
    def __init__(self, model=None, max_usd=None):
        self.model = model or os.environ.get('MODEL', 'gemini-4-hydrogen')
        self.key = os.environ.get('GEMINI_API_KEY', '')
        uv = os.environ.get('USE_VERTEX')
        self.use_vertex = (uv == '1') or (uv != '0' and not self.key)
        self.project = os.environ.get('GOOGLE_CLOUD_PROJECT') or os.environ.get('CLOUD_ML_PROJECT_ID', '')
        self.location = os.environ.get('GOOGLE_CLOUD_LOCATION', 'global')
        self._auth_lock = threading.Lock()
        self._creds = None
        self.max_usd = max_usd
        self.spent = 0.0
        self.tokens_in = 0
        self.tokens_out = 0
        self.calls = 0
        if self.model == 'mock':
            here = os.path.dirname(os.path.abspath(__file__))
            with open(os.path.join(here, '..', 'tests', 'mock_answers.json'), encoding='utf-8') as f:
                self.mock = json.load(f)

    def _vertex_auth(self, force_refresh=False):
        import google.auth
        from google.auth.transport.requests import Request
        with self._auth_lock:
            if self._creds is None:
                self._creds, proj = google.auth.default(scopes=['https://www.googleapis.com/auth/cloud-platform'])
                if not self.project and proj:
                    self.project = proj
            if force_refresh or not self._creds.valid or not self._creds.token:
                self._creds.refresh(Request())
            if not self.project:
                try:
                    mr = requests.get(
                        'http://metadata.google.internal/computeMetadata/v1/project/project-id',
                        headers={'Metadata-Flavor': 'Google'}, timeout=2)
                    if mr.ok:
                        self.project = mr.text.strip()
                except requests.RequestException:
                    pass
            if not self.project:
                raise RuntimeError('GOOGLE_CLOUD_PROJECT is required when USE_VERTEX=1')
            if self.location == 'global':
                url = VERTEX_GLOBAL % (self.project, self.model)
            else:
                url = VERTEX_REGIONAL % (self.location, self.project, self.location, self.model)
            return url, {'Authorization': 'Bearer ' + self._creds.token}

    def cost(self, tin, tout):
        pin, pout = PRICES.get(self.model, (4, 20))  # unknown model: assume the highest price
        pin = float(os.environ.get('PRICE_IN_PER_M') or pin)
        pout = float(os.environ.get('PRICE_OUT_PER_M') or pout)
        return tin / 1e6 * pin + tout / 1e6 * pout

    def chat(self, turns, system, pid=''):
        """turns: list of (role, text) with role 'user' or 'model'. Returns (text, usd)."""
        if self.max_usd is not None and self.spent >= self.max_usd:
            raise BudgetExceeded('budget of $%.2f used' % self.max_usd)
        self.calls += 1
        if self.model == 'mock':
            n_user = sum(1 for r, _ in turns if r == 'user')
            answers = self.mock.get(pid) or self.mock['default']
            return json.dumps(answers[min(n_user, len(answers)) - 1]), 0.0
        body = {
            'systemInstruction': {'parts': [{'text': system}]},
            'contents': [{'role': r, 'parts': [{'text': t}]} for r, t in turns],
            'generationConfig': {'responseMimeType': 'application/json', 'temperature': 0.2,
                                 'maxOutputTokens': int(os.environ.get('MAX_OUTPUT_TOKENS', '32768'))},
        }
        last = None
        force_refresh = False
        for attempt in range(8):
            try:
                if self.use_vertex:
                    url, headers = self._vertex_auth(force_refresh=force_refresh)
                    force_refresh = False
                else:
                    url, headers = API % self.model, {'x-goog-api-key': self.key}
                r = requests.post(url, json=body, timeout=600, headers=headers)
            except requests.RequestException as e:
                last = str(e)
            else:
                if r.status_code == 200:
                    d = r.json()
                    u = d.get('usageMetadata', {})
                    tin = u.get('promptTokenCount', 0)
                    tout = u.get('candidatesTokenCount', 0) + u.get('thoughtsTokenCount', 0)
                    usd = self.cost(tin, tout)
                    self.spent += usd
                    self.tokens_in += tin
                    self.tokens_out += tout
                    try:
                        text = ''.join(p.get('text', '') for p in d['candidates'][0]['content']['parts']
                                       if not p.get('thought'))
                    except (KeyError, IndexError):
                        text = ''
                    return text, usd
                last = '%s %s' % (r.status_code, r.text[:300])
                if r.status_code == 401 and self.use_vertex and attempt < 2:
                    force_refresh = True
                    continue
                if r.status_code not in (429, 500, 502, 503, 504):
                    raise RuntimeError('model call failed: ' + last)
            time.sleep(min(120, 2 ** attempt + random.random() * 3))
        raise RuntimeError('model call kept failing: %s' % last)


def parse_json(text):
    """Model output -> dict; tolerates ```json fences."""
    t = text.strip()
    if t.startswith('```'):
        t = t.split('\n', 1)[1] if '\n' in t else t
        t = t.rsplit('```', 1)[0]
    try:
        return json.loads(t)
    except json.JSONDecodeError:
        a, b = t.find('{'), t.rfind('}')
        if a >= 0 and b > a:
            return json.loads(t[a:b + 1])
        raise
