"""Offline end-to-end test: mock model, two problems, local output folder. Run: python tests/test_local.py"""
import json, os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = tempfile.mkdtemp(prefix='pdb_test_')
os.environ.update(OUT=OUT, MODEL='mock', THREADS='2', STRESS_RUNS='60')
sys.path.insert(0, os.path.join(HERE, '..', 'pipeline'))
import sources, store, main  # noqa: E402

main.OUT = OUT
sources.cf_statement = lambda url, min_gap=0: {'statement': 'Split w into two even parts.', 'limits': '1 s',
                                               'samples': [{'input': '8\n', 'output': 'YES\n'}]}
neenza = {'2274': {'title': 'Maximum Consecutive Floors Without Special Floors', 'description': 'floors...',
                   'examples': "[{'example_text': 'Input: bottom = 2, top = 9, special = [4,6]\\nOutput: 3'}]",
                   'constraints': "['1 <= special.length <= 105']", 'hints': '[]',
                   'code_snippets': "{'cpp': 'class Solution {}'}"}}
sources.lc_list = lambda: ([], neenza)
items = [
    {'id': 'CF 4A', 'src': 'cf', 'title': 'Watermelon', 'url': 'https://codeforces.com/problemset/problem/4/A',
     'rating': 800, 'tags': ['math'], 'tier': 'B', 'existing': False},
    {'id': 'LC 2274', 'src': 'lc', 'title': 'Maximum Consecutive Floors Without Special Floors',
     'url': 'https://leetcode.com/problems/maximum-consecutive-floors-without-special-floors/', 'difficulty': 'Medium',
     'rating': 1333, 'tags': ['Array', 'Sorting'], 'tier': 'A', 'existing': False, 'paid': False},
    {'id': 'CF 1A', 'src': 'cf', 'title': 'Theatre Square', 'url': 'x', 'tier': 'A', 'existing': False, 'interactive': True},
    {'id': 'LC 9999', 'src': 'lc', 'title': 'Premium one', 'url': 'x', 'tier': 'P', 'existing': False, 'paid': True},
]
store.write_text(os.path.join(OUT, 'manifest.jsonl'), '\n'.join(json.dumps(i) for i in items) + '\n')
main.solve()
main.import_existing(os.path.join(HERE, '..', 'data', 'guide_kb.json.gz'))
main.export()
cf = store.read_json(os.path.join(OUT, 'results', 'cf', 'CF_4A.json'))
lc = store.read_json(os.path.join(OUT, 'results', 'lc', 'LC_2274.json'))
assert cf['status'] == 'samples+stress' and cf['attempts'] == 2, cf
assert lc['status'] == 'samples+stress' and lc['attempts'] == 1, lc
assert '// ---- driver ----' not in lc['cpp'] and 'main' in lc['driver_cpp']
assert store.read_json(os.path.join(OUT, 'results', 'cf', 'CF_1A.json'))['status'] == 'skipped_interactive'
assert not os.path.exists(os.path.join(OUT, 'results', 'lc', 'LC_9999.json'))  # premium tier P is not solved by default
rows = store.read_jsonl(os.path.join(OUT, 'export', 'problems.jsonl'))
kb = store.read_jsonl(os.path.join(OUT, 'export', 'voice_kb_extra', 'problemdb_01.jsonl'))
assert len(kb) == 2 and len(rows) > 4000, (len(kb), len(rows))
print('ALL OK', OUT, len(rows), 'rows')
