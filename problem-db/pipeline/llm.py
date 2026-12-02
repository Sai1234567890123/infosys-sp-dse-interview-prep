"""Gemini client (REST, API key from the environment) with cost tracking and retries.

The key comes from the GEMINI_API_KEY environment variable, which Cloud Run fills from Secret Manager.
Set MODEL=mock to run the whole pipeline offline (tests/mock_answers.json).
"""
import json
import os
import random
import time

import requests

API = 'https://generativelanguage.googleapis.com/v1beta/models/%s:generateContent'
# USD per million tokens. Defaults are gemini-4-neon's standard (non-batch) prices; override with env vars.
PRICE_IN = float(os.environ.get('PRICE_IN_PER_M', '3'))
PRICE_OUT = float(os.environ.get('PRICE_OUT_PER_M', '15'))


class BudgetExceeded(Exception):
    pass


class Model:
    def __init__(self, model=None, max_usd=None):
        self.model = model or os.environ.get('MODEL', 'gemini-4-neon')
        self.key = os.environ.get('GEMINI_API_KEY', '')
        self.max_usd = max_usd
        self.spent = 0.0
        self.tokens_in = 0
        self.tokens_out = 0
        self.calls = 0
        if self.model == 'mock':
            here = os.path.dirname(os.path.abspath(__file__))
            with open(os.path.join(here, '..', 'tests', 'mock_answers.json'), encoding='utf-8') as f:
                self.mock = json.load(f)

    def cost(self, tin, tout):
        return tin / 1e6 * PRICE_IN + tout / 1e6 * PRICE_OUT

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
        for attempt in range(8):
            try:
                r = requests.post(API % self.model, json=body, timeout=600,
                                  headers={'x-goog-api-key': self.key})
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
