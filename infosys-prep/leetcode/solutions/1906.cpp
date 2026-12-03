// LC 1906 Minimum Absolute Difference Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minDifference(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        // pre[i][v] = how many times value v appears in nums[0..i-1]; values are only 1..100
        vector<array<int, 101>> pre(n + 1);
        pre[0].fill(0);
        for (int i = 0; i < n; i++) { pre[i + 1] = pre[i]; pre[i + 1][nums[i]]++; }
        vector<int> ans;
        for (auto& q : queries) {
            int l = q[0], r = q[1], prev = -1, best = INT_MAX;
            for (int v = 1; v <= 100; v++) {
                if (pre[r + 1][v] - pre[l][v] == 0) continue;     // v not in nums[l..r]
                if (prev != -1) best = min(best, v - prev);       // closest values are adjacent in value order
                prev = v;
            }
            ans.push_back(best == INT_MAX ? -1 : best);           // only one distinct value -> -1
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,4,8}; vector<vector<int>> q{{0,1},{1,2},{2,3},{0,3}}; ok &= Solution().minDifference(a, q) == vector<int>{2,1,4,1}; }
    { vector<int> a{4,5,2,2,7,10}; vector<vector<int>> q{{2,3},{0,2},{0,5},{3,5}}; ok &= Solution().minDifference(a, q) == vector<int>{-1,1,1,3}; }
    mt19937 rng(30);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % (it % 2 ? 5 : 100);
        vector<vector<int>> q; vector<int> exp;
        for (int t = 0; t < 10; t++) {
            int l = rng() % (n - 1), r = l + 1 + rng() % (n - 1 - l); q.push_back({l, r});
            int b = INT_MAX; for (int i = l; i <= r; i++) for (int j = i + 1; j <= r; j++) if (a[i] != a[j]) b = min(b, abs(a[i] - a[j]));
            exp.push_back(b == INT_MAX ? -1 : b);
        }
        if (Solution().minDifference(a, q) != exp) ok = false;
    }
    cout << (ok ? "OK 1906" : "FAIL 1906") << "\n";
}
