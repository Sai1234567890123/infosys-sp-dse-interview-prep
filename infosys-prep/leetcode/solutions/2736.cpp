// LC 2736 Maximum Sum Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maximumSumQueries(vector<int>& nums1, vector<int>& nums2, vector<vector<int>>& queries) {
        int n = nums1.size(), q = queries.size();
        vector<int> ys(nums2.begin(), nums2.end());          // compress nums2 values
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int m = ys.size();
        vector<int> bit(m + 1, -1);                          // BIT over reversed y-rank: prefix max = max over y >= value
        auto upd = [&](int i, int v) { for (; i <= m; i += i & -i) bit[i] = max(bit[i], v); };
        auto qry = [&](int i) { int r = -1; for (; i > 0; i -= i & -i) r = max(r, bit[i]); return r; };
        vector<int> pi(n), qi(q);
        iota(pi.begin(), pi.end(), 0); iota(qi.begin(), qi.end(), 0);
        sort(pi.begin(), pi.end(), [&](int a, int b) { return nums1[a] > nums1[b]; });
        sort(qi.begin(), qi.end(), [&](int a, int b) { return queries[a][0] > queries[b][0]; });
        vector<int> ans(q);
        int j = 0;
        for (int k : qi) {
            int x = queries[k][0], y = queries[k][1];
            while (j < n && nums1[pi[j]] >= x) {             // insert every point that passes the x test
                int r = lower_bound(ys.begin(), ys.end(), nums2[pi[j]]) - ys.begin();
                upd(m - r, nums1[pi[j]] + nums2[pi[j]]);
                j++;
            }
            int r = lower_bound(ys.begin(), ys.end(), y) - ys.begin();   // first y-rank >= y
            ans[k] = (r == m) ? -1 : qry(m - r);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a, vector<int>& b, vector<vector<int>>& qs) {
    vector<int> r;
    for (auto &q : qs) { int best = -1; for (size_t j = 0; j < a.size(); j++) if (a[j] >= q[0] && b[j] >= q[1]) best = max(best, a[j] + b[j]); r.push_back(best); }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{4,3,1,2}, b{2,4,9,5}; vector<vector<int>> q{{4,1},{1,3},{2,5}}; ok &= Solution().maximumSumQueries(a, b, q) == vector<int>({6,10,7}); }
    { vector<int> a{3,2,5}, b{2,3,4}; vector<vector<int>> q{{4,4},{3,2},{1,1}}; ok &= Solution().maximumSumQueries(a, b, q) == vector<int>({9,9,9}); }
    { vector<int> a{2,1}, b{2,3}; vector<vector<int>> q{{3,3}}; ok &= Solution().maximumSumQueries(a, b, q) == vector<int>({-1}); }
    if (!ok) { cout << "FAIL 2736 examples\n"; return 0; }
    mt19937 rng(3);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10, qn = 1 + rng() % 10;
        vector<int> a(n), b(n); for (int i = 0; i < n; i++) a[i] = 1 + rng() % 10, b[i] = 1 + rng() % 10;
        vector<vector<int>> q(qn); for (auto &v : q) v = {(int)(1 + rng() % 11), (int)(1 + rng() % 11)};
        if (Solution().maximumSumQueries(a, b, q) != brute(a, b, q)) { cout << "FAIL 2736 brute\n"; return 0; }
    }
    cout << "OK 2736\n";
}
