// LC 3277 Maximum XOR Score Subarray Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maximumSubarrayXor(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        // score(i, j) = score(i, j-1) ^ score(i+1, j)   (one reduction step, Pascal-style)
        // best[i][j] = max score of any subarray inside [i, j]
        vector<vector<int>> best(n, vector<int>(n, 0));
        vector<int> below(n), cur(n);          // score rows for start i+1 and start i
        for (int i = n - 1; i >= 0; i--) {
            cur[i] = nums[i];
            best[i][i] = nums[i];
            for (int j = i + 1; j < n; j++) {
                cur[j] = cur[j - 1] ^ below[j];
                best[i][j] = max({cur[j], best[i][j - 1], best[i + 1][j]});
            }
            swap(below, cur);
        }
        vector<int> ans;
        ans.reserve(queries.size());
        for (auto& q : queries) ans.push_back(best[q[0]][q[1]]);
        return ans;
    }
};
// ---- tests ----
int score(vector<int> a) {
    while (a.size() > 1) { for (size_t i = 0; i + 1 < a.size(); i++) a[i] ^= a[i + 1]; a.pop_back(); }
    return a[0];
}
int main() {
    bool ok = true;
    {
        vector<int> a = {2,8,4,32,16,1}; vector<vector<int>> q = {{0,2},{1,4},{0,5}};
        vector<int> exp = {12,60,60};
        if (Solution().maximumSubarrayXor(a, q) != exp) { ok = false; cout << "FAIL 3277 ex1\n"; }
    }
    {
        vector<int> a = {0,7,3,2,8,5,1}; vector<vector<int>> q = {{0,3},{1,5},{2,4},{2,6},{5,6}};
        vector<int> exp = {7,14,11,14,5};
        if (Solution().maximumSubarrayXor(a, q) != exp) { ok = false; cout << "FAIL 3277 ex2\n"; }
    }
    mt19937 rng(3277);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 9 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 64;
        vector<vector<int>> q; vector<int> exp;
        for (int z = 0; z < 5; z++) {
            int l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
            q.push_back({l, r});
            int b = 0;
            for (int i = l; i <= r; i++) for (int j = i; j <= r; j++) b = max(b, score(vector<int>(a.begin() + i, a.begin() + j + 1)));
            exp.push_back(b);
        }
        if (Solution().maximumSubarrayXor(a, q) != exp) { ok = false; cout << "FAIL 3277 random\n"; }
    }
    if (ok) cout << "OK 3277\n";
}
