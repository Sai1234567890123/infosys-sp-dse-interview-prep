// LC 2374 Node With Highest Edge Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int edgeScore(vector<int>& edges) {
        int n = edges.size();
        vector<long long> score(n, 0);        // sum of labels can reach ~n^2/2 = 5e9, needs 64-bit
        for (int i = 0; i < n; i++) score[edges[i]] += i;   // node i adds its label to its target
        int best = 0;
        for (int v = 1; v < n; v++)
            if (score[v] > score[best]) best = v;            // strict '>' keeps the smallest index on ties
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& e) {
    int n = e.size(), best = -1; long long bs = -1;
    for (int v = 0; v < n; v++) { long long s = 0; for (int i = 0; i < n; i++) if (e[i] == v) s += i; if (s > bs) { bs = s; best = v; } }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> e, int exp, const char* name) {
        int r = Solution().edgeScore(e); if (r != exp) { ok = false; cout << name << " got " << r << "\n"; }
    };
    check({1,0,0,0,0,7,7,5}, 7, "ex1");
    check({2,0,0,2}, 0, "ex2");
    mt19937 rng(2374);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 9; vector<int> e(n);
        for (int i = 0; i < n; i++) { do e[i] = rng() % n; while (e[i] == i); }
        check(e, brute(e), "brute");
    }
    { int n = 100000; vector<int> e(n, 0); e[0] = 1; check(e, 0, "overflow"); }   // node 0 score ~5e9
    cout << (ok ? "OK 2374" : "FAIL 2374") << "\n";
}
