"""Pick LeetCode problems for every Infosys topic. Inputs: the free LeetCode problem set (neenza/leetcode-problems
merged_problems.json), zerotrac contest ratings, the Infosys 945 + 2026 lists. Output: leetcode/candidates.json"""
import os, csv, json, re, sys, collections
sys.path.insert(0, '/home/user/infosys-sp-dse-interview-prep/infosys-prep/scripts')
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'scripts'))  # repo layout: infosys-prep/scripts
_a = sys.argv; sys.argv = [_a[0]]
import score_kumar_k as S
import os; LC = os.environ.get("LCDIR", "/tmp/claude-0/-home-user/73a82b37-b102-5bda-8a3b-6a2e80e9e26b/scratchpad/lc")
D = '/mnt/project-files/infosys-prep/'
probs = json.load(open(LC + '/merged.json'))['questions']
rat = {}
for l in open(LC + '/ratings.txt').read().split('\n')[1:]:
    p = l.split('\t')
    if len(p) > 2: rat[p[1]] = round(float(p[0]))
# LeetCode numbers already linked to Infosys questions
refs = collections.defaultdict(set)
for q in csv.DictReader(open(D + 'infosys_sp_dse_questions_full.csv', encoding='utf-8')):
    txt = ' '.join(q[k] for k in ('key_idea', 'solution', 'notes', 'statement', 'brief'))
    for n in re.findall(r'(?:LeetCode|LC)\s*#?\s*(\d{1,4})\b', txt): refs[n].add(q['id'] + ' ' + q['title'])
for q in csv.DictReader(open(D + '2026_questions/infosys_2026_questions_master.csv', encoding='utf-8')):
    txt = q['LeetCode'] + ' ' + q['Match note']
    for n in re.findall(r'(?:LeetCode|LC)\s*#?\s*(\d{1,4})\b', txt): refs[n].add(q['ID'] + ' ' + q['Title'])

def coarse(tags):
    t = set(tags); p = set(); tp = set()
    if 'Dynamic Programming' in t:
        tp.add('DP')
        if 'Bitmask' in t: p.add('DP-bitmask')
        elif 'Tree' in t or 'Binary Tree' in t: p.add('DP-tree')
        elif 'Matrix' in t: p.add('DP-grid')
        elif 'Game Theory' in t: p.add('DP-games')
        elif 'Probability and Statistics' in t: p.add('DP-probability')
        elif 'Combinatorics' in t: p.add('DP-counting')
        elif 'Topological Sort' in t or 'Graph' in t: p.add('DP-graph/DAG')
        elif 'Monotonic Queue' in t: p.add('DP-optimization')
        elif 'String' in t: p.add('DP-two-strings')
        else: p.add('DP-linear')
    M = [('Greedy', 'Greedy-exchange/constructive', 'Greedy'), ('Sorting', 'Greedy-sorting', 'Sorting'),
         ('Heap (Priority Queue)', 'Greedy-heap', 'Heap'), ('Hash Table', 'Hashing/counting', 'Hashing'),
         ('Counting', 'Hashing/counting', 'Hashing'), ('Simulation', 'Implementation/simulation', 'Implementation'),
         ('Two Pointers', 'Two-pointers/sliding-window', 'Two Pointers/Sliding Window'),
         ('Sliding Window', 'Two-pointers/sliding-window', 'Two Pointers/Sliding Window'),
         ('Prefix Sum', 'Prefix-sums/difference', 'Arrays'), ('Bit Manipulation', 'Bit-manipulation/XOR', 'Bit Manipulation'),
         ('Number Theory', 'Number-theory', 'Math/Number Theory'), ('Math', 'Number-theory', 'Math/Number Theory'),
         ('Combinatorics', 'Combinatorics/math', 'Combinatorics'), ('String Matching', 'String-algorithms', 'Strings'),
         ('Rolling Hash', 'String-algorithms', 'Strings'), ('Breadth-First Search', 'Graph-BFS/DFS', 'Graphs'),
         ('Depth-First Search', 'Graph-BFS/DFS', 'Graphs'), ('Graph', 'Graph-BFS/DFS', 'Graphs'),
         ('Backtracking', 'Recursion/backtracking', 'Recursion/Backtracking'), ('Recursion', 'Recursion/backtracking', 'Recursion/Backtracking'),
         ('Segment Tree', 'Segment-tree/BIT', 'Segment Tree/BIT'), ('Binary Indexed Tree', 'Segment-tree/BIT', 'Segment Tree/BIT'),
         ('Tree', 'Tree-traversal', 'Trees'), ('Binary Tree', 'Tree-traversal', 'Trees'), ('Stack', 'Stack/monotonic', 'Stack/Queue'),
         ('Monotonic Stack', 'Stack/monotonic', 'Stack/Queue'), ('Queue', 'Stack/monotonic', 'Stack/Queue'),
         ('Linked List', 'Linked-list', 'Linked List'), ('Matrix', 'Matrix/grid-simulation', 'Matrix'),
         ('Binary Search', 'Binary-search-basic', 'Binary Search'), ('Shortest Path', 'Shortest-path', 'Graphs'),
         ('Union Find', 'DSU/MST', 'DSU'), ('Minimum Spanning Tree', 'DSU/MST', 'DSU'),
         ('Topological Sort', 'Topological-sort', 'Graphs'), ('Geometry', 'Geometry', 'Geometry'),
         ('Array', None, 'Arrays'), ('String', None, 'Strings'), ('Database', 'SQL', 'SQL')]
    for tag, pat, top in M:
        if tag in t:
            if pat and not (pat == 'Greedy-exchange/constructive' and 'Sorting' in t): p.add(pat)
            tp.add(top)
    if 'Greedy-sorting' in p and 'Greedy' not in t: tp.add('Greedy')
    if 'String' in t and not p: p.add('String-algorithms')
    if not p and 'Array' in t: p.add('Implementation/simulation')
    return p, tp

SKIP = {'Database', 'Shell', 'Concurrency', 'Interactive'}
out = []
for x in probs:
    tags = x.get('topics') or []
    if SKIP & set(tags): continue
    if 'Design' in tags and 'Dynamic Programming' not in tags: continue
    fid = x['frontend_id']
    p, tp = coarse(tags)
    if not p: continue
    est = rat.get(fid) or {'Easy': 1200, 'Medium': 1600, 'Hard': 2100}[x['difficulty']]
    m, near, pred = S.score(p, tp, est)
    out.append(dict(id=fid, title=x['title'], slug=x['problem_slug'], diff=x['difficulty'], tags=tags,
                    zr=rat.get(fid), est=est, pats=sorted(p), topics=sorted(tp), pre_match=m, pre_pred=pred, near=near,
                    refs=sorted(refs.get(fid, []))))
json.dump(out, open(D + 'leetcode/candidates_all.json', 'w'), ensure_ascii=False)
print(len(out), 'candidates;', sum(1 for o in out if o['refs']), 'already linked to Infosys questions')
c = collections.Counter(o['diff'] for o in out); print(c)
import statistics
for th in (60, 65, 70, 75, 80):
    s = [o for o in out if o['pre_match'] >= th]
    print(th, len(s), collections.Counter(o['diff'] for o in s))
