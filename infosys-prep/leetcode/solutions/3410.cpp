// LC 3410 Maximize Subarray Sum After Removing All Occurrences of One Element
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // segment tree node: total, best prefix, best suffix, best subarray (empty allowed = 0)
    struct Node { long long sum, pre, suf, best; };
    vector<Node> t;
    int n;
    static Node leaf(long long v) { long long g = max(0LL, v); return {v, g, g, g}; }
    static Node merge(const Node& a, const Node& b) {
        return {a.sum + b.sum, max(a.pre, a.sum + b.pre), max(b.suf, b.sum + a.suf),
                max({a.best, b.best, a.suf + b.pre})};          // best may cross the middle
    }
    void build(int node, int l, int r, vector<int>& a) {
        if (l == r) { t[node] = leaf(a[l]); return; }
        int m = (l + r) / 2;
        build(2 * node, l, m, a); build(2 * node + 1, m + 1, r, a);
        t[node] = merge(t[2 * node], t[2 * node + 1]);
    }
    void update(int node, int l, int r, int pos, long long v) {
        if (l == r) { t[node] = leaf(v); return; }
        int m = (l + r) / 2;
        if (pos <= m) update(2 * node, l, m, pos, v); else update(2 * node + 1, m + 1, r, pos, v);
        t[node] = merge(t[2 * node], t[2 * node + 1]);
    }
public:
    long long maxSubarraySum(vector<int>& nums) {
        n = nums.size();
        int mx = *max_element(nums.begin(), nums.end());
        if (mx < 0) return mx;                  // all negative: best is the single largest element
        t.assign(4 * n, Node{0, 0, 0, 0});
        build(1, 0, n - 1, nums);
        long long ans = t[1].best;              // no removal
        map<int, vector<int>> pos;
        for (int i = 0; i < n; i++) if (nums[i] < 0) pos[nums[i]].push_back(i);   // removing x >= 0 never helps
        for (auto& [x, idx] : pos) {
            for (int i : idx) update(1, 0, n - 1, i, 0);   // "removing" = value 0, it then joins its neighbours
            ans = max(ans, t[1].best);
            for (int i : idx) update(1, 0, n - 1, i, x);   // restore
        }
        return ans;
    }
};
// ---- tests ----
long long kadane(vector<long long>& a) { long long best = LLONG_MIN, cur = 0; for (auto x : a) { cur = max(x, cur + x); best = max(best, cur); } return best; }
long long brute(vector<int>& a) {
    vector<long long> b(a.begin(), a.end()); long long best = kadane(b);
    for (int x : set<int>(a.begin(), a.end())) {
        vector<long long> c; for (int y : a) if (y != x) c.push_back(y);
        if (!c.empty()) best = max(best, kadane(c));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a = {-3,2,-2,-1,3,-2,3}; if (Solution().maxSubarraySum(a) != 7) { ok = false; cout << "FAIL 3410 ex1\n"; } }
    { vector<int> a = {1,2,3,4}; if (Solution().maxSubarraySum(a) != 10) { ok = false; cout << "FAIL 3410 ex2\n"; } }
    mt19937 rng(38);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 13) - 8;
        if (Solution().maxSubarraySum(a) != brute(a)) { ok = false; cout << "FAIL 3410 brute\n"; }
    }
    { vector<int> a(100000); for (auto& x : a) x = (int)(rng() % 2000001) - 1000000; auto t0 = clock(); Solution().maxSubarraySum(a);
      if ((double)(clock() - t0) / CLOCKS_PER_SEC > 2.0) { ok = false; cout << "FAIL 3410 slow\n"; } }
    if (ok) cout << "OK 3410\n";
}
