// LC 3489 Zero Array Transformation IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minZeroArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size(), q = queries.size(), ans = 0;
        // each index is independent: it needs a subset of the vals of queries covering it summing to nums[i]
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) continue;               // already zero, needs no query
            bitset<1001> can; can[0] = 1;             // can[s] = sum s reachable with queries so far
            int need = -1;
            for (int k = 0; k < q; k++) {
                int l = queries[k][0], r = queries[k][1], v = queries[k][2];
                if (l <= i && i <= r) can |= can << v;    // 0/1 knapsack step: use this query or not
                if (can[nums[i]]) { need = k + 1; break; }   // first prefix length that works
            }
            if (need == -1) return -1;
            ans = max(ans, need);                     // all indices must be done, so take the max
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, const vector<vector<int>>& qs) {
    int n = a.size(), q = qs.size();
    for (int k = 0; k <= q; k++) {
        bool all = true;
        for (int i = 0; i < n && all; i++) {
            vector<int> vals; for (int t = 0; t < k; t++) if (qs[t][0] <= i && i <= qs[t][1]) vals.push_back(qs[t][2]);
            bool f = false;
            for (int m = 0; m < (1 << vals.size()) && !f; m++) { int s = 0; for (size_t b = 0; b < vals.size(); b++) if (m >> b & 1) s += vals[b]; f = s == a[i]; }
            all = f;
        }
        if (all) return k;
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{2,0,2}; vector<vector<int>> q{{0,2,1},{0,2,1},{1,1,3}}; ok &= Solution().minZeroArray(a, q) == 2; }
    { vector<int> a{4,3,2,1}; vector<vector<int>> q{{1,3,2},{0,2,1}}; ok &= Solution().minZeroArray(a, q) == -1; }
    { vector<int> a{1,2,3,2,1}; vector<vector<int>> q{{0,1,1},{1,2,1},{2,3,2},{3,4,1},{4,4,1}}; ok &= Solution().minZeroArray(a, q) == 4; }
    { vector<int> a{1,2,3,2,6}; vector<vector<int>> q{{0,1,1},{0,2,1},{1,4,2},{4,4,4},{3,4,1},{4,4,5}}; ok &= Solution().minZeroArray(a, q) == 4; }
    mt19937 rng(35);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4, q = 1 + rng() % 9; vector<int> a(n); for (auto& x : a) x = rng() % 8;
        vector<vector<int>> qs; for (int t = 0; t < q; t++) { int l = rng() % n, r = l + rng() % (n - l); qs.push_back({l, r, 1 + (int)(rng() % 4)}); }
        if (Solution().minZeroArray(a, qs) != brute(a, qs)) ok = false;
    }
    cout << (ok ? "OK 3489" : "FAIL 3489") << "\n";
}
