"""Knowledge base: loads data/kb.json.gz and answers searches with BM25 (no extra deps)."""
import gzip, json, math, os, re
from collections import Counter, defaultdict

TOKEN = re.compile(r"[a-z0-9]+")
STOP = set("""a an the of to in on for and or is are be with by at as from that this it its into
given find return print output input each all any you your we can will which what how number
array string one two""".split())

# words people say vs words in the notes
SYN = {
    'dp': ['dynamic', 'programming'], 'dynamic': ['dp'], 'bfs': ['breadth'], 'dfs': ['depth'],
    'lis': ['increasing', 'subsequence'], 'lcs': ['common', 'subsequence'], 'mst': ['spanning'],
    'knapsack': ['knapsack', 'dp'], 'xor': ['xor', 'bitwise'], 'binary': ['bisect'],
}


def toks(text):
    out = []
    for t in TOKEN.findall((text or '').lower()):
        if t in STOP:
            continue
        if len(t) > 4 and t.endswith('s'):
            t = t[:-1]
        out.append(t)
    return out


def norm_id(q):
    return re.sub(r'[^a-z0-9]', '', q.lower())


class KB:
    def __init__(self, path=None):
        path = path or os.environ.get('KB_PATH') or os.path.join(os.path.dirname(__file__), '..', 'data', 'kb.json.gz')
        with gzip.open(path, 'rt', encoding='utf-8') as f:
            data = json.load(f)
        self.built = data.get('built')
        self.labels = data.get('labels', {})
        self.counts = data.get('counts', {})
        self.docs = data['docs']
        self.playbook = data.get('playbook', [])
        self.by_id = {}
        for i, d in enumerate(self.docs):
            self.by_id[norm_id(d['id'])] = i
            bare = norm_id(re.sub(r'^(CF|LC|KG|KDP)\s+', '', d['id']))
            self.by_id.setdefault(bare, i)
            if d['src'] == 'lc':
                self.by_id.setdefault('leetcode' + bare, i)
        self._index(self.docs, 'd')
        self._index(self.playbook, 'p')

    def _index(self, items, kind):
        tf, df, ln = [], Counter(), []
        for d in items:
            # title and patterns count more than the long fields
            if kind == 'd':
                text = ' '.join([d.get('title', '')] * 3 + [' '.join(d.get('patterns', []))] * 2 +
                                [' '.join(d.get('topics', [])), d.get('brief', ''), d.get('statement', ''),
                                 d.get('key_idea', '')])
            else:
                text = (d['title'] + ' ') * 3 + d['text']
            c = Counter(toks(text))
            tf.append(c)
            ln.append(sum(c.values()) or 1)
            df.update(c.keys())
        n = len(items) or 1
        idf = {t: math.log(1 + (n - v + 0.5) / (v + 0.5)) for t, v in df.items()}
        post = defaultdict(list)
        for i, c in enumerate(tf):
            for t, v in c.items():
                post[t].append((i, v))
        setattr(self, kind + '_idx', (post, idf, ln, sum(ln) / n))

    def _bm25(self, kind, query, k=8, k1=1.4, b=0.7):
        post, idf, ln, avg = getattr(self, kind + '_idx')
        qt = toks(query)
        qt += [s for t in qt for s in SYN.get(t, [])]
        score = defaultdict(float)
        for t in set(qt):
            for i, v in post.get(t, ()):
                score[i] += idf[t] * v * (k1 + 1) / (v + k1 * (1 - b + b * ln[i] / avg))
        return sorted(score.items(), key=lambda x: -x[1])[:k]

    def get(self, pid):
        i = self.by_id.get(norm_id(pid or ''))
        return self.docs[i] if i is not None else None

    def search(self, query, k=6, source=None):
        hits = []
        exact = self.get(query)
        if exact:
            hits.append(exact)
        for i, _ in self._bm25('d', query, k=k * 4):
            d = self.docs[i]
            if source and d['src'] != source:
                continue
            if d not in hits:
                hits.append(d)
            if len(hits) >= k:
                break
        return hits

    def playbook_search(self, query, k=3):
        return [self.playbook[i] for i, _ in self._bm25('p', query, k=k)]

    def summary(self, d, with_code=False):
        """Short form for the model: enough to coach, without flooding the context."""
        keep = ['id', 'title', 'url', 'rating', 'difficulty', 'patterns', 'brief', 'statement', 'sample',
                'key_idea', 'steps', 'complexity', 'dry_run', 'notes', 'related', 'tests']
        out = {k: d[k] for k in keep if d.get(k)}
        out['source'] = self.labels.get(d['src'], d['src'])
        for k in ('statement', 'steps', 'dry_run', 'notes', 'related'):
            if k in out and len(out[k]) > 1500:
                out[k] = out[k][:1500] + ' ...'
        if with_code and d.get('cpp'):
            out['cpp'] = d['cpp'][:6000]
        out['has_cpp'] = bool(d.get('cpp'))
        return out

    def card(self, d):
        """What the web page shows on screen."""
        return {k: d.get(k) for k in ('id', 'src', 'title', 'url', 'rating', 'difficulty', 'patterns', 'brief',
                                      'statement', 'sample', 'key_idea', 'steps', 'complexity', 'dry_run',
                                      'cpp', 'notes', 'related', 'tests') if d.get(k)} | {'source': self.labels.get(d['src'], d['src'])}
