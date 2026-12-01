// LC 3480 Maximize Subarrays After Removing One Conflicting Pair
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxSubarrays(int n, vector<vector<int>>& conflictingPairs) {
        vector<vector<int>> byRight(n + 1);             // byRight[b] = list of smaller ends a
        for (auto& p : conflictingPairs) {
            int a = min(p[0], p[1]), b = max(p[0], p[1]);
            byRight[b].push_back(a);
        }
        long long base = 0;
        vector<long long> bonus(n + 1, 0);              // bonus[a] = extra subarrays if top pair (with left a) is removed
        int top1 = 0, top2 = 0;                         // two largest left ends among pairs with b <= r
        for (int r = 1; r <= n; r++) {
            for (int a : byRight[r]) {
                if (a > top1) { top2 = top1; top1 = a; }
                else if (a > top2) top2 = a;
            }
            base += r - top1;                           // valid left ends: top1+1 .. r
            bonus[top1] += top1 - top2;                 // without that pair, left ends top2+1 .. r
        }
        return base + *max_element(bonus.begin() + 1, bonus.end());
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>>& P) {
    long long best = 0;
    for (int skip = 0; skip < (int)P.size(); skip++) {
        long long c = 0;
        for (int l = 1; l <= n; l++) for (int r = l; r <= n; r++) { bool good = true;
            for (int i = 0; i < (int)P.size(); i++) if (i != skip) { int a = min(P[i][0], P[i][1]), b = max(P[i][0], P[i][1]); if (l <= a && b <= r) good = false; }
            c += good; }
        best = max(best, c);
    }
    return best;
}
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{2,3},{1,4}}, b = {{1,2},{2,5},{3,5}};
    ok &= s.maxSubarrays(4, a) == 9; ok &= s.maxSubarrays(5, b) == 12;
    mt19937 rng(18);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 8 + 2, m = rng() % (2 * n) + 1; vector<vector<int>> P;
        for (int i = 0; i < m; i++) { int x = rng() % n + 1, y = rng() % n + 1; while (y == x) y = rng() % n + 1; P.push_back({x, y}); }
        if (s.maxSubarrays(n, P) != brute(n, P)) ok = false;
    }
    cout << (ok ? "OK 3480" : "FAIL 3480") << endl;
}
