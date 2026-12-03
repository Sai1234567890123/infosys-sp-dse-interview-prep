"""Choose the LeetCode list: every LeetCode problem already linked to an Infosys question, plus a quota per
Infosys pattern (share of that pattern among the 945 + 2026 questions), filled with the best-matching Medium/Hard
problems. Output: leetcode/selected.json in study-priority order."""
import json, glob, collections, sys
D = '/mnt/project-files/infosys-prep/'
A = json.load(open(D + 'leetcode/candidates_all.json'))
P = collections.Counter()
for f in glob.glob(D + 'raw_notes/inf_notes*.jsonl'):
    for l in open(f, errors='replace'):
        try: o = json.loads(l)
        except Exception: continue
        p = o.get('patterns') or []; p = [p] if isinstance(p, str) else p
        P.update(x for x in p if isinstance(x, str))
P['DP-optimization'] += P.pop('DP-optimization (prefix/monotonic/CHT/D&C)', 0)
P.pop('SQL', None); P.pop('Other', None)
TOTAL = int(sys.argv[1]) if len(sys.argv) > 1 else 900
tot = sum(P.values())
quota = {p: max(10, min(110, round(TOTAL * c / tot))) for p, c in P.items()}
SEED = {
 'DP-knapsack': [416, 494, 322, 518, 474, 1049, 879, 377, 1155, 2585, 956, 1449, 805, 1774, 1981, 2518, 2787, 2902, 3082, 1235, 2742],
 'DP-LIS': [300, 354, 673, 1626, 1964, 368, 646, 2407, 1671, 334, 2111, 1691, 960, 1048, 2370, 1027],
 'DP-interval': [312, 1000, 1547, 1039, 664, 546, 516, 1312, 375, 87, 1690, 877, 486, 1130, 1563, 1771],
 'DP-state-machine': [121, 122, 123, 188, 309, 714, 198, 213, 740, 801, 552, 1220, 935, 2400, 1186, 2209],
 'DP-partition': [410, 1335, 813, 1278, 132, 1043, 2478, 139, 1105, 1745, 2707, 1977, 3077],
 'DP-digit': [233, 600, 902, 1012, 357, 2376, 2719, 2801, 3007, 2827],
 'Binary-search-on-answer': [875, 1011, 1482, 1283, 2064, 1552, 2226, 1870, 2187, 2513, 2528, 2141, 2439, 2616, 3048, 1760, 668, 719],
}
byid = {o['id']: o for o in A}
for p, ids in SEED.items():
    for i in ids:
        o = byid.get(str(i))
        if not o: print('missing/paid', p, i); continue
        if p not in o['pats']: o['pats'] = sorted(set(o['pats']) | {p})
        o['seed'] = p
chosen = {o['id']: o for o in A if o['refs'] or o.get('seed')}
for o in chosen.values(): o['why'] = 'linked' if o['refs'] else 'seed:' + o['seed']
for p, q in sorted(quota.items(), key=lambda x: -x[1]):
    have = sum(1 for o in chosen.values() if p in o['pats'])
    pool = sorted((o for o in A if p in o['pats'] and o['diff'] != 'Easy' and o['id'] not in chosen),
                  key=lambda o: (-o['pre_match'], -o['pre_pred'], abs(o['est'] - 1750)))
    for o in pool[:max(0, q - have)]:
        o['why'] = 'quota:' + p; chosen[o['id']] = o
sel = sorted(chosen.values(), key=lambda o: (0 if o['refs'] else 1, -o['pre_pred'], -o['pre_match']))
for i, o in enumerate(sel): o['order'] = i + 1
json.dump(sel, open(D + 'leetcode/selected.json', 'w'), ensure_ascii=False, indent=0)
print(len(sel), collections.Counter(o['diff'] for o in sel))
print({p: (quota[p], sum(1 for o in sel if p in o['pats'])) for p in quota})
