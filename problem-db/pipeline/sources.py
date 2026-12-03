"""Problem lists and statements.

Codeforces: official API for the list (name, rating, tags, solved count); the statement page for text and samples.
LeetCode:   LeetCode's public GraphQL for the full list and free statements; falls back to the open
            neenza/leetcode-problems dump (2,913 free problems) and zerotrac contest ratings.
Statements are only used as model input. The database stores the model's paraphrase plus the link.
"""
import ast
import html
import json
import re
import time

import requests

UA = {'User-Agent': 'Mozilla/5.0 (problem-db study pipeline)'}
NEENZA = 'https://raw.githubusercontent.com/neenza/leetcode-problems/master/merged_problems.json'
ZEROTRAC = 'https://raw.githubusercontent.com/zerotrac/leetcode_problem_rating/main/ratings.txt'
LC_GQL = 'https://leetcode.com/graphql'

_last_cf = [0.0]


def _get(url, tries=4, **kw):
    for i in range(tries):
        try:
            r = requests.get(url, headers=UA, timeout=60, **kw)
            if r.status_code == 200:
                return r
        except requests.RequestException:
            pass
        time.sleep(2 + 3 * i)
    return None


# ---------------- Codeforces ----------------

def cf_list():
    r = _get('https://codeforces.com/api/problemset.problems')
    if r is None:
        raise RuntimeError('Codeforces API not reachable')
    d = r.json()['result']
    solved = {(s['contestId'], s['index']): s.get('solvedCount', 0) for s in d['problemStatistics']}
    out = []
    for p in d['problems']:
        if 'contestId' not in p:
            continue
        c, i = p['contestId'], p['index']
        out.append({'id': 'CF %d%s' % (c, i), 'src': 'cf', 'title': p['name'],
                    'url': 'https://codeforces.com/problemset/problem/%d/%s' % (c, i),
                    'rating': p.get('rating'), 'tags': p.get('tags', []), 'solved': solved.get((c, i), 0),
                    'interactive': p.get('type') != 'PROGRAMMING' or 'interactive' in p.get('tags', [])})
    return out


def _text(el):
    if el is None:
        return ''
    lines = el.find_all('div', class_='test-example-line')
    if lines:
        return '\n'.join(x.get_text() for x in lines) + '\n'
    for br in el.find_all('br'):
        br.replace_with('\n')
    t = el.get_text()
    return t.strip('\n') + '\n'


def cf_statement(url, min_gap=2.0):
    """Returns {'statement', 'samples': [{'input','output'}], 'limits'} or None. Polite: >= min_gap s between hits."""
    from bs4 import BeautifulSoup
    wait = _last_cf[0] + min_gap - time.time()
    if wait > 0:
        time.sleep(wait)
    _last_cf[0] = time.time()
    r = _get(url)
    if r is None:
        return None
    soup = BeautifulSoup(r.text, 'html.parser')
    ps = soup.find('div', class_='problem-statement')
    if ps is None:
        return None
    samples = []
    for st in ps.find_all('div', class_='sample-test'):
        ins = st.find_all('div', class_='input')
        outs = st.find_all('div', class_='output')
        for a, b in zip(ins, outs):
            samples.append({'input': _text(a.find('pre')), 'output': _text(b.find('pre'))})
    hdr = ps.find('div', class_='header')
    limits = ''
    if hdr:
        tl = hdr.find('div', class_='time-limit')
        ml = hdr.find('div', class_='memory-limit')
        limits = ' '.join(x.get_text(' ', strip=True) for x in (tl, ml) if x)
    parts = []
    for child in ps.find_all('div', recursive=False):
        cls = child.get('class') or []
        if 'header' in cls or 'sample-tests' in cls:
            continue
        parts.append(child.get_text('\n', strip=True))
    text = re.sub(r'\$\$\$', '$', '\n\n'.join(p for p in parts if p))
    return {'statement': text, 'samples': samples, 'limits': limits}


# ---------------- LeetCode ----------------

def _gql(query, variables):
    for i in range(4):
        try:
            r = requests.post(LC_GQL, json={'query': query, 'variables': variables},
                              headers=dict(UA, Referer='https://leetcode.com/problemset/'), timeout=60)
            if r.status_code == 200:
                return r.json().get('data')
        except requests.RequestException:
            pass
        time.sleep(3 + 5 * i)
    return None


def lc_list_graphql():
    q = '''query l($skip:Int,$limit:Int){problemsetQuestionList:questionList(categorySlug:"",limit:$limit,skip:$skip,filters:{}){
      total:totalNum questions:data{frontendQuestionId:questionFrontendId title titleSlug difficulty isPaidOnly
      topicTags{name}}}}'''
    out, skip = [], 0
    while True:
        d = _gql(q, {'skip': skip, 'limit': 500})
        if not d:
            return None
        qs = d['problemsetQuestionList']['questions']
        out += qs
        skip += len(qs)
        if not qs or skip >= d['problemsetQuestionList']['total']:
            return out


def _lit(v):
    if isinstance(v, str):
        try:
            return ast.literal_eval(v)
        except (ValueError, SyntaxError):
            return v
    return v


def lc_list():
    ratings = {}
    r = _get(ZEROTRAC)
    if r is not None:
        for line in r.text.split('\n')[1:]:
            p = line.split('\t')
            if len(p) > 4:
                ratings[p[1]] = {'rating': round(float(p[0])), 'slug': p[4], 'title': p[2]}
    neenza = {}
    r = _get(NEENZA)
    if r is not None:
        for q in r.json()['questions']:
            neenza[str(q['frontend_id'])] = q
    items = {}
    gql = lc_list_graphql()
    for q in gql or []:
        n = str(q['frontendQuestionId'])
        items[n] = {'title': q['title'], 'slug': q['titleSlug'], 'difficulty': q['difficulty'],
                    'paid': q['isPaidOnly'], 'tags': [t['name'] for t in q.get('topicTags') or []]}
    for n, q in neenza.items():
        items.setdefault(n, {'title': q['title'], 'slug': q['problem_slug'], 'difficulty': q['difficulty'],
                             'paid': False, 'tags': list(_lit(q.get('topics')) or [])})
    for n, z in ratings.items():
        items.setdefault(n, {'title': z['title'], 'slug': z['slug'], 'difficulty': '', 'paid': None, 'tags': []})
    out = []
    for n, it in items.items():
        if not n.isdigit():
            continue
        out.append({'id': 'LC %s' % n, 'src': 'lc', 'title': it['title'],
                    'url': 'https://leetcode.com/problems/%s/' % it['slug'], 'slug': it['slug'],
                    'difficulty': it['difficulty'], 'rating': (ratings.get(n) or {}).get('rating'),
                    'tags': it['tags'], 'paid': it['paid'], 'in_dump': n in neenza})
    return out, neenza


def lc_statement(item, neenza):
    """Returns {'statement', 'examples': [text], 'constraints', 'signature'} or None (premium / unreachable)."""
    n = item['id'].split()[1]
    q = neenza.get(n)
    if q:
        snip = _lit(q.get('code_snippets')) or {}
        ex = [e.get('example_text', '') for e in (_lit(q.get('examples')) or []) if isinstance(e, dict)]
        return {'statement': q.get('description', ''), 'examples': ex,
                'constraints': '\n'.join(_lit(q.get('constraints')) or []),
                'hints': '\n'.join(_lit(q.get('hints')) or []),
                'signature': snip.get('cpp', '') if isinstance(snip, dict) else ''}
    d = _gql('''query q($s:String!){question(titleSlug:$s){content isPaidOnly hints exampleTestcases
                codeSnippets{langSlug code}}}''', {'s': item['slug']})
    qq = (d or {}).get('question')
    if not qq or qq.get('isPaidOnly') or not qq.get('content'):
        return None
    txt = html.unescape(re.sub(r'<sup>(.*?)</sup>', r'^\1', qq['content']))
    txt = re.sub(r'<[^>]+>', '', txt)
    sig = next((c['code'] for c in qq.get('codeSnippets') or [] if c['langSlug'] == 'cpp'), '')
    return {'statement': txt, 'examples': [], 'constraints': '', 'hints': '\n'.join(qq.get('hints') or []),
            'signature': sig}
