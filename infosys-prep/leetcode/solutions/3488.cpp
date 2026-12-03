// LC 3488 Closest Equal Element Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> solveQueries(vector<int>& nums, vector<int>& queries) {
        int n = nums.size();
        unordered_map<int, vector<int>> pos;           // value -> its indices in increasing order
        for (int i = 0; i < n; i++) pos[nums[i]].push_back(i);
        vector<int> best(n, -1);
        for (auto& [v, idx] : pos) {
            int m = idx.size();
            if (m < 2) continue;                       // no other equal element
            for (int t = 0; t < m; t++) {
                // nearest equal elements are the cyclic neighbours in idx
                int nxt = idx[(t + 1) % m], prv = idx[(t - 1 + m) % m];
                int d1 = (nxt - idx[t] + n) % n;       // distance walking forward around the circle
                int d2 = (idx[t] - prv + n) % n;       // distance walking backward
                best[idx[t]] = min(d1, d2);
            }
        }
        vector<int> ans;
        for (int q : queries) ans.push_back(best[q]);
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,1,4,1,3,2}, q{0,3,5}; ok &= Solution().solveQueries(a, q) == vector<int>({2,-1,3}); }
    { vector<int> a{1,2,3,4}, q{0,1,2,3}; ok &= Solution().solveQueries(a, q) == vector<int>({-1,-1,-1,-1}); }
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 4;
        vector<int> q(n); iota(q.begin(), q.end(), 0); vector<int> exp;
        for (int i = 0; i < n; i++) {
            int b = -1;
            for (int j = 0; j < n; j++) if (j != i && a[j] == a[i]) { int d = abs(i - j); d = min(d, n - d); if (b < 0 || d < b) b = d; }
            exp.push_back(b);
        }
        if (Solution().solveQueries(a, q) != exp) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3488" : "FAIL 3488") << "\n";
}
