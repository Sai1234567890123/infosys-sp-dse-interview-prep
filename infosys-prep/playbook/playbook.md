# Exam playbook

Everything for the coding round on one page: how to read a question, which pattern it is, which C++ to write, and how to pass every hidden test. The pattern cards and the day-by-day plan for the 2026 papers are in the **2026 papers** tab. This page doesn't repeat them.

## The 60-second routine for every question

1. **Read the output first.** What exactly is printed: a count, a min/max, yes/no, a construction? Is it "modulo 1e9+7"? Modulo almost always means counting: DP or combinatorics.
2. **Read the constraints next.** They tell you the complexity you need (table below), and that usually narrows it to 2 or 3 patterns.
3. **Name the pattern** from the signal table. Write the DP state, the greedy key or the check function as one line in a comment before you code.
4. **Work the sample by hand** with that idea. If the sample disagrees, the idea is wrong. Fix it now, not after 40 lines of code.
5. **Write the brute force first if the fast idea isn't clear in 5 minutes.** It earns the small test cases (marks are per test case) and later checks the fast version.
6. **Before submitting**, run the sample, then n = 1, all values equal, and the largest values (overflow).

## Constraints tell you the algorithm

| n (or the biggest number) | Allowed time | What usually fits |
|---|---|---|
| n <= 10 | O(n! * n) | Try every permutation (next_permutation), backtracking |
| n <= 20 | O(2^n * n) | Bitmask: every subset, bitmask DP, meet in the middle at n <= 40 |
| n <= 100 | O(n^4) | 4 nested loops, interval DP with an extra dimension |
| n <= 500 | O(n^3) | Interval DP, Floyd-Warshall, 3 loops |
| n <= 5,000 | O(n^2) | 2D DP, all pairs, LIS in O(n^2), two-sequence DP |
| n <= 2 * 10^5 | O(n log n) | Sort + greedy, binary search, heap, BIT / segment tree, Dijkstra |
| n <= 10^6 to 10^7 | O(n) | Prefix sums, two pointers, sliding window, monotonic stack, sieve |
| n up to 10^9 to 10^18 | O(log n) or O(sqrt n) | Math formula, binary search on the answer, matrix power, fast power, digit DP |
| sum of values <= 10^5 | O(n * sum) | Knapsack over the sum |
| Values <= 10^6 but n large | O(maxV log maxV) | Count array + sieve-style loops over multiples |

Rule of thumb: about 10^8 simple operations per second in C++. With 12 hidden tests, the largest tests are where TLE shows up.

## Signal to pattern

Read the statement for these words. The last column is how many worked LeetCode problems for that pattern are in the **LeetCode (new)** tab (pick it in the pattern filter).

| The statement says... | Pattern | First move | Template | Practise |
|---|---|---|---|---|
| "number of ways", "count arrangements", answer mod 1e9+7 | DP-counting / Combinatorics | dp over positions with the state the rule needs; or nCr if choices are independent | modular | {{count:DP-counting}} + {{count:Combinatorics/math}} |
| "maximum/minimum total" over a sequence, each step depends on the previous few | DP-linear | dp[i] = best ending at i; write the recurrence from the last choice | - | {{count:DP-linear}} |
| "you may use X once", "at most k skips/waivers" | DP-state-machine | add a small dimension: dp[i][used] or dp[i][k] | - | {{count:DP-state-machine}} |
| buy/sell, cooldown, fee, "holding / not holding" | DP-state-machine | two or three states per day | - | {{count:DP-state-machine}} |
| choose items under a weight/budget/capacity | DP-knapsack | dp[capacity], loop capacity down for 0/1 items | knapsack | {{count:DP-knapsack}} |
| "split into k contiguous parts", "partition the array/string" | DP-partition | dp[parts][i] = min over j of dp[parts-1][j] + cost(j, i) | - | {{count:DP-partition}} |
| merge/burst/cut segments, cost depends on a segment | DP-interval | dp[l][r] over increasing length, try every split | interval_dp | {{count:DP-interval}} |
| two strings: align, edit, common subsequence, interleave | DP-two-strings | dp[i][j] on prefixes | two_strings_dp | {{count:DP-two-strings}} |
| grid, move right/down, path sum or count | DP-grid | dp[r][c] from top and left; two walkers: dp[step][r1][r2] | - | {{count:DP-grid}} |
| "longest increasing/chain", "envelopes", "stack boxes" | DP-LIS | sort by one key, LIS on the other with lower_bound | lis | {{count:DP-LIS}} |
| n <= 20 and "visit all", "assign each", "every subset" | DP-bitmask | dp[mask][last] or dp[mask] | bitmask_dp | {{count:DP-bitmask}} |
| "count numbers in [L, R] whose digits..." | DP-digit | f(R) - f(L-1), state (pos, tight, extra) | digit_dp | {{count:DP-digit}} |
| a tree and "for every node", "choose nodes with no two adjacent" | DP-tree / rerooting | dp[node][taken] from children; reroot for "every node as root" | rerooting | {{count:DP-tree}} |
| DAG, "longest path", "number of paths" | DP-graph/DAG | topological order, then relax | topo_sort | {{count:DP-graph/DAG}} |
| two players, optimal play, "who wins" | DP-games | win[state] = some move reaches a losing state; Grundy XOR for independent piles | - | {{count:DP-games}} |
| "expected value", "probability" | DP-probability | dp over states with probabilities; sum p * value | - | {{count:DP-probability}} |
| dp[i] = max over a window of dp[j] | DP-optimization | monotonic deque; or prefix max | monotonic_deque | {{count:DP-optimization}} |
| "maximise how many" under a budget, "minimum number of operations" | Greedy-sorting | sort by the right key (end time, cost, ratio) and take | - | {{count:Greedy-sorting}} |
| "always pick the best available right now", schedule tasks, merge k lists | Greedy-heap | priority_queue; sort by start, heap by end | - | {{count:Greedy-heap}} |
| "construct any valid", "rearrange", "minimum swaps", exchange argument | Greedy-exchange/constructive | prove that swapping two neighbours in the wrong order never helps | - | {{count:Greedy-exchange/constructive}} |
| "minimise the maximum", "maximise the minimum", "smallest capacity/speed/days" | Binary-search-on-answer | write ok(x) as a greedy simulation; it must be monotonic | binary_search_answer | {{count:Binary-search-on-answer}} |
| sorted array, "find position/first/last", rotated array | Binary-search-basic | lower_bound / upper_bound | - | {{count:Binary-search-basic}} |
| "longest/shortest subarray/substring with at most/at least" | Two-pointers/sliding-window | expand right, shrink left while invalid | sliding_window | {{count:Two-pointers/sliding-window}} |
| "pairs with sum/difference", "sorted, find two/three" | Two-pointers / Hashing | sort + two pointers, or a hash map of seen values | - | {{count:Hashing/counting}} |
| "subarray sum equals k", "divisible by k", "equal 0s and 1s" | Prefix-sums + hashing | count of each prefix (or prefix mod k) seen so far | subarray_sum_hash | {{count:Prefix-sums/difference}} |
| "add v to range [l, r]" many times, then read | Prefix-sums/difference | difference array | difference_array | {{count:Prefix-sums/difference}} |
| "next greater/smaller", "sum of min/max over all subarrays", histogram | Stack/monotonic | monotonic stack, contribution counting | monotonic_stack | {{count:Stack/monotonic}} |
| range queries with updates, "count smaller before me", inversions | Segment-tree/BIT | BIT for sums/counts, segment tree for max/min or range updates | fenwick, segment_tree | {{count:Segment-tree/BIT}} |
| grid, "minimum steps", "spread", "rotting", "islands" | Graph-BFS/DFS | BFS (multi-source if many starts), DFS/flood fill for components | bfs_grid | {{count:Graph-BFS/DFS}} |
| weighted edges, "cheapest/shortest/minimum time" | Shortest-path | Dijkstra (w >= 0), 0-1 BFS, Bellman-Ford for "at most k edges" | dijkstra | {{count:Shortest-path}} |
| "prerequisites", "order of tasks", "detect a cycle" | Topological-sort | Kahn's BFS on in-degrees | topo_sort | {{count:Topological-sort}} |
| "connect all", "groups/components", "are x and y connected", minimum cost to connect | DSU/MST | union-find; Kruskal for MST | dsu, kruskal | {{count:DSU/MST}} |
| tree, "distance between nodes", "ancestor", "path queries" | Tree-traversal (+ LCA) | DFS order, depths; binary lifting for many queries | lca | {{count:Tree-traversal}} |
| "generate all", "every combination/permutation", n small | Recursion/backtracking | choose / recurse / undo; prune early | - | {{count:Recursion/backtracking}} |
| XOR of subarrays/pairs/subsets, "flip bits", powers of 2 | Bit-manipulation/XOR | prefix XOR; trie for max pair XOR; linear basis for subsets | xor_trie, xor_basis | {{count:Bit-manipulation/XOR}} |
| gcd, lcm, primes, divisors, "divisible by" | Number-theory | sieve / spf; loop divisors to sqrt; gcd properties | sieve, modular | {{count:Number-theory}} |
| substring search, repeats, period, "prefix that is also a suffix" | String-algorithms | Z-function or KMP; hashing for many comparisons | kmp_z | {{count:String-algorithms}} |
| "simulate the process", rotations, matrix spiral/rotate | Implementation / Matrix | write it straight; watch indices and off-by-one | - | {{count:Implementation/simulation}} + {{count:Matrix/grid-simulation}} |
| reverse/merge/cycle in a linked list | Linked-list | dummy head; slow/fast pointers | - | {{count:Linked-list}} |
| n up to 1e18 and a recurrence | Matrix power | k x k matrix raised to n | matrix_power | - |

## C++ speed kit

The STL calls that save the most time in an exam:

| Task | Code | Cost |
|---|---|---|
| Sort descending | `sort(a.rbegin(), a.rend());` | O(n log n) |
| Sort by a custom key | `sort(v.begin(), v.end(), [](auto &x, auto &y){ return x.second < y.second; });` | O(n log n) |
| Sort pairs by first, then second descending | `sort(..., [](auto&x, auto&y){ return x.first != y.first ? x.first < y.first : x.second > y.second; });` | |
| First element >= x / > x | `lower_bound(a.begin(), a.end(), x) - a.begin()` / `upper_bound` | O(log n) |
| Count of x in a sorted array | `upper_bound(..x) - lower_bound(..x)` | O(log n) |
| Remove duplicates (sorted) | `a.erase(unique(a.begin(), a.end()), a.end());` | O(n) |
| Coordinate compression | sort + unique, then `lower_bound` for each value | O(n log n) |
| Sum (no overflow) | `accumulate(a.begin(), a.end(), 0LL)` (the **0LL** matters) | O(n) |
| Prefix sums in place | `partial_sum(a.begin(), a.end(), a.begin());` | O(n) |
| Min / max of a vector | `*min_element(...)`, `*max_element(...)`, `auto [mn, mx] = minmax_element(...)` | O(n) |
| k-th smallest without full sort | `nth_element(a.begin(), a.begin() + k, a.end());` | O(n) |
| 0, 1, 2, ... n-1 | `iota(idx.begin(), idx.end(), 0);` | O(n) |
| Min-heap | `priority_queue<ll, vector<ll>, greater<ll>> pq;` | O(log n) per op |
| Heap of pairs by first ascending | `priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;` | |
| Ordered set with duplicates | `multiset<ll> ms; ms.erase(ms.find(x));` (erase ONE copy; `ms.erase(x)` removes all) | O(log n) |
| Largest / smallest in a set | `*ms.rbegin()`, `*ms.begin()` | O(1) |
| Floor/ceil in a set | `auto it = s.lower_bound(x); if (it != s.begin()) prev(it)...` | O(log n) |
| Fast hash map | `unordered_map<ll,int> m; m.reserve(n * 2);` (use `map` if order matters) | O(1) avg |
| Does a key exist | `m.count(k)` or `m.find(k) != m.end()` (`m[k]` silently inserts 0) | |
| Bits set | `__builtin_popcountll(x)`, lowest bit `x & -x`, `__builtin_ctzll(x)`, highest bit `63 - __builtin_clzll(x)` | O(1) |
| gcd / lcm | `gcd(a, b)`, `a / gcd(a, b) * b` (divide first to avoid overflow) | O(log) |
| Integer ceil(a / b), a, b > 0 | `(a + b - 1) / b` | |
| Integer square root | `ll r = sqrtl(x); while (r * r > x) r--; while ((r+1)*(r+1) <= x) r++;` | |
| String to number and back | `stoll(s)`, `to_string(x)` | |
| Split a line by commas | `stringstream ss(line); string tok; while (getline(ss, tok, ',')) ...` | |
| Read until end of input | `while (cin >> x) { ... }` | |
| Next permutation (all orders) | `sort(a.begin(), a.end()); do { ... } while (next_permutation(a.begin(), a.end()));` | O(n!) |
| 2D vector | `vector<vector<ll>> dp(n + 1, vector<ll>(m + 1, 0));` | |
| Fill with "infinity" | `const ll INF = 4e18;` or `LLONG_MAX / 4` (so INF + INF doesn't overflow) | |
| Reverse a string | `reverse(s.begin(), s.end());` | O(n) |
| Character tricks | `c - 'a'`, `isdigit(c)`, `isalpha(c)`, `tolower(c)`, `toupper(c)` | |

Habits that prevent most bugs:
- `using ll = long long;` and use `ll` for every sum, product, answer and counter. `int` overflows past about 2.1 * 10^9.
- Multiply before you compare: `a * d < c * b` instead of `a / b < c / d` (no floating point).
- Write `1LL * a * b % MOD` when `a` and `b` are `int`.
- `'\n'` instead of `endl`. `endl` flushes every line and can cause TLE.
- Put `ios::sync_with_stdio(false); cin.tie(nullptr);` at the start of `main` and never mix `scanf`/`printf` with `cin`/`cout` after it.
- After `cin >> n;`, call `cin.ignore();` (or `getline` twice) before reading a whole line with `getline`.
- Declare big arrays globally or as `vector`s. A local `int a[1000000]` can crash the stack.
- Recursion deeper than about 10^5 can crash. Write DFS iteratively with your own stack for long chains.

## Templates

Every template below is compiled and tested (`playbook/templates.cpp`, all checks pass, most against a brute force). Type them from memory once each before the exam.

### Exam skeleton
{{tpl:skeleton}}

### Binary search on the answer
{{tpl:binary_search_answer}}

### 2D prefix sums
{{tpl:prefix_2d}}

### Difference array
{{tpl:difference_array}}

### Sliding window
{{tpl:sliding_window}}

### Subarray sum = k (prefix sums + hashing)
{{tpl:subarray_sum_hash}}

### Kadane
{{tpl:kadane}}

### Monotonic stack (contribution technique)
{{tpl:monotonic_stack}}

### Monotonic deque (window max, window DP)
{{tpl:monotonic_deque}}

### Union-find (DSU)
{{tpl:dsu}}

### Kruskal MST
{{tpl:kruskal}}

### BFS on a grid
{{tpl:bfs_grid}}

### Dijkstra
{{tpl:dijkstra}}

### Topological sort
{{tpl:topo_sort}}

### Fenwick tree (BIT) and inversions
{{tpl:fenwick}}

### Segment tree with lazy range add
{{tpl:segment_tree}}

### Modular arithmetic and nCr
{{tpl:modular}}

### Sieve and factorisation
{{tpl:sieve}}

### Z-function and KMP
{{tpl:kmp_z}}

### LIS in O(n log n)
{{tpl:lis}}

### 0/1 knapsack
{{tpl:knapsack}}

### Two-string DP (edit distance / LCS)
{{tpl:two_strings_dp}}

### Interval DP
{{tpl:interval_dp}}

### Bitmask DP
{{tpl:bitmask_dp}}

### Digit DP
{{tpl:digit_dp}}

### LCA (binary lifting)
{{tpl:lca}}

### Matrix power
{{tpl:matrix_power}}

### XOR trie (max pair XOR)
{{tpl:xor_trie}}

### XOR basis (max subset XOR)
{{tpl:xor_basis}}

### Rerooting
{{tpl:rerooting}}

### Stress test (find the failing case yourself)
{{tpl:stress_test}}

## Passing every hidden test case

Most lost test cases come from these. Go down the list before you submit.

| Check | What goes wrong | Fix |
|---|---|---|
| Overflow | sum of 10^5 values of 10^9, or a product of two 10^5 values | `ll` everywhere; `1LL *`; `accumulate(..., 0LL)` |
| Modulo | negative result after subtraction; forgetting mod after a multiply | `((x % M) + M) % M`; mod after every `+` and `*` |
| Smallest input | n = 1, empty string, k = 0, a single node tree | handle before the main loop; test it |
| All equal / all same sign | ties in sorting; all negative values (Kadane starting at 0 is wrong) | start best at the first element or `-INF` |
| Largest input | O(n^2) at n = 10^5; recursion depth; `endl` | check complexity against the table; iterative DFS; `'\n'` |
| Duplicates | `set` drops them; `lower_bound` vs `upper_bound` | `multiset`; decide strict vs non-strict on purpose |
| Off by one | inclusive ranges, 1-indexed input, "at most" vs "less than" | write the range on paper; test on the sample with the indices |
| Unreachable / impossible | printing INF or garbage instead of -1 | check for INF before printing |
| Input format | extra spaces, comma-separated, multiple test cases, a line of text | read with `getline` and parse; follow the sample input exactly |
| Output format | extra spaces, wrong case ("YES" vs "Yes"), decimals | copy the format from the sample; `fixed << setprecision(k)` |
| Floating point | `sqrt`/`pow` rounding, comparing doubles | stay in integers; `pow` returns double, never use it for integers |
| Global state | arrays not reset between test cases | build containers inside `solve()` |

**Stress testing in 5 minutes.** If you have time and a failing hidden test: write `brute()` (the obvious slow version), then loop over small random inputs and compare (template above). Small inputs, including zeros and negatives, find bugs fastest.

## When you're stuck

- **Write the brute force and submit it.** Marks are per test case, and small tests often make up a third or more of the cases.
- **Shrink the problem.** Solve n = 1, 2, 3 by hand. Write the answers in a row and look for the pattern (it's often a formula or a simple DP).
- **Change the view.** Count each element's contribution instead of each subarray. Fix the answer and check it (binary search). Sort first and see if the order stops mattering. Go backwards in time.
- **Add a dimension.** If a greedy fails on a "use once" or "at most k" rule, it's a DP with that extra index.
- **Move on after 25 to 30 minutes** without progress, and come back with fresh eyes.

## Coding style that helps in the exam and the interview

- One `solve()` per question, helpers above it, short names that mean something (`cnt`, `best`, `pre`, `dp`).
- A one-line comment at the top: the state or greedy rule and the complexity. It saves you when you come back to a question, and in the interview it's the first thing to say.
- No `#define int long long` tricks you can't explain. In the interview, say "I use long long because the sum can reach 10^14".
- In the interview: say the brute force and its complexity first, then the improvement and why it's correct, then code it, then trace a small example aloud. Mention the edge cases you handled.

## Where to practise in this guide

1. **2026 papers** tab: the closest to what Infosys sets now, with 26 pattern cards and the day-by-day plan to Dec 6.
2. **LeetCode (new)** tab: tick "Only ones linked to Infosys questions" first, then pick a pattern from the table above and sort by prediction index.
3. **Infosys questions** tab: filter by pattern, sort by prediction index, do the top 5 per pattern.
4. **CF Top 150** and the **Codeforces DP** / **Greedy** tabs for Q3 and Q4 level practice (1400 to 1900).
