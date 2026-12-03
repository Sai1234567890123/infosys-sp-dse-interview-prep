// LC 3624 Number of Integers With Popcount-Depth Equal to K II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    vector<vector<int>> bit;                 // bit[d] = Fenwick tree counting indices whose depth is d
    void add(int d, int i, int v) { for (i++; i <= n; i += i & -i) bit[d][i] += v; }
    int sum(int d, int i) { int s = 0; for (i++; i > 0; i -= i & -i) s += bit[d][i]; return s; }   // [0, i]
    int depth(long long x) {                 // number of popcount steps until x becomes 1
        int d = 0;
        while (x != 1) { x = __builtin_popcountll(x); d++; }
        return d;                            // at most 5 for x <= 1e15
    }
public:
    vector<int> popcountDepth(vector<long long>& nums, vector<vector<long long>>& queries) {
        n = nums.size();
        bit.assign(6, vector<int>(n + 1, 0));
        vector<int> dep(n);
        for (int i = 0; i < n; i++) { dep[i] = depth(nums[i]); add(dep[i], i, 1); }
        vector<int> ans;
        for (auto& q : queries) {
            if (q[0] == 1) {
                int l = q[1], r = q[2], k = q[3];
                ans.push_back(sum(k, r) - (l ? sum(k, l - 1) : 0));
            } else {
                int i = q[1];
                add(dep[i], i, -1);          // remove old depth, insert new one
                dep[i] = depth(q[2]);
                add(dep[i], i, 1);
            }
        }
        return ans;
    }
};
// ---- tests ----
int dep(long long x) { int d = 0; while (x != 1) { x = __builtin_popcountll(x); d++; } return d; }
int main() {
    Solution sol; bool ok = true;
    vector<long long> a = {2,4}, b = {3,5,6}, c = {1,2};
    vector<vector<long long>> qa = {{1,0,1,1},{2,1,1},{1,0,1,0}}, qb = {{1,0,2,2},{2,1,4},{1,1,2,1},{1,0,1,0}}, qc = {{1,0,1,1},{2,0,3},{1,0,0,1},{1,0,0,2}};
    ok &= sol.popcountDepth(a, qa) == vector<int>({2,1});
    ok &= sol.popcountDepth(b, qb) == vector<int>({3,1,0});
    ok &= sol.popcountDepth(c, qc) == vector<int>({1,0,1});
    mt19937_64 rng(3624);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<long long> v(n); for (auto& x : v) x = rng() % 1000 + 1;
        vector<long long> w = v; vector<vector<long long>> qs; vector<int> exp;
        for (int i = 0; i < 10; i++) {
            if (rng() % 2) { long long l = rng() % n, r = rng() % n; if (l > r) swap(l, r); long long k = rng() % 4; qs.push_back({1, l, r, k});
                int c2 = 0; for (long long j = l; j <= r; j++) c2 += dep(w[j]) == k; exp.push_back(c2); }
            else { long long idx = rng() % n, val = rng() % 1000 + 1; qs.push_back({2, idx, val}); w[idx] = val; }
        }
        if (sol.popcountDepth(v, qs) != exp) ok = false;
    }
    puts(ok ? "OK 3624" : "FAIL 3624");
}
