// LC 3547 Maximum Sum of Edge Values in a Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxScore(int n, vector<vector<int>>& edges) {
        // Connected with every degree <= 2: the graph is a path (m = n-1) or a cycle (m = n).
        bool cycle = (int)edges.size() == n;
        // Best layout: put n in the middle and place n-1, n-2, ... alternately on the right and left,
        // so big numbers sit next to big numbers. Example n = 6: 2 4 6 5 3 1.
        deque<long long> d = {(long long)n};
        for (int v = n - 1; v >= 1; v--) {
            if ((n - v) % 2 == 1) d.push_back(v);
            else d.push_front(v);
        }
        long long score = 0;
        for (size_t i = 0; i + 1 < d.size(); i++) score += d[i] * d[i + 1];
        if (cycle) score += d.front() * d.back();      // the ends hold 1 and 2 and are adjacent
        return score;
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>>& edges) {
    vector<long long> val(n); iota(val.begin(), val.end(), 1); long long best = 0;
    do { long long s = 0; for (auto& e : edges) s += val[e[0]] * val[e[1]]; best = max(best, s); } while (next_permutation(val.begin(), val.end()));
    return best;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> e = {{0,1},{1,2},{2,3}};
        if (Solution().maxScore(4, e) != 23) { ok = false; cout << "FAIL 3547 ex1\n"; }
    }
    {
        vector<vector<int>> e = {{0,3},{4,5},{2,0},{1,3},{2,4},{1,5}};
        if (Solution().maxScore(6, e) != 82) { ok = false; cout << "FAIL 3547 ex2\n"; }
    }
    mt19937 rng(20);
    for (int t = 0; t < 200 && ok; t++) {
        int n = rng() % 8 + 2; vector<int> p(n); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng);
        vector<vector<int>> e; for (int i = 0; i + 1 < n; i++) e.push_back({p[i], p[i + 1]});
        if (n >= 3 && rng() % 2) e.push_back({p[n - 1], p[0]});       // close the cycle
        if (Solution().maxScore(n, e) != brute(n, e)) { ok = false; cout << "FAIL 3547 brute n=" << n << "\n"; }
    }
    {   // large n: products need 64-bit
        vector<vector<int>> e; for (int i = 0; i + 1 < 50000; i++) e.push_back({i, i + 1}); e.push_back({49999, 0});
        if (Solution().maxScore(50000, e) <= 0) { ok = false; cout << "FAIL 3547 big\n"; }
    }
    if (ok) cout << "OK 3547\n";
}
