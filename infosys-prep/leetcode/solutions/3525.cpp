// LC 3525 Find X Value of Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct Node { int prod; int cnt[5]; };          // product mod k, and #prefixes with each product mod k
    int K, N;
    vector<Node> tr;
    Node leaf(int v) { Node nd{v % K, {0,0,0,0,0}}; nd.cnt[nd.prod] = 1; return nd; }
    Node merge(const Node &a, const Node &b) {
        Node r{a.prod * b.prod % K, {0,0,0,0,0}};
        for (int x = 0; x < K; x++) r.cnt[x] += a.cnt[x];                   // prefixes ending in the left half
        for (int x = 0; x < K; x++) r.cnt[a.prod * x % K] += b.cnt[x];     // whole left half + prefix of right
        return r;
    }
    void build(int o, int l, int r, vector<int> &a) {
        if (l == r) { tr[o] = leaf(a[l]); return; }
        int m = (l + r) / 2; build(2*o, l, m, a); build(2*o+1, m+1, r, a);
        tr[o] = merge(tr[2*o], tr[2*o+1]);
    }
    void update(int o, int l, int r, int i, int v) {
        if (l == r) { tr[o] = leaf(v); return; }
        int m = (l + r) / 2;
        if (i <= m) update(2*o, l, m, i, v); else update(2*o+1, m+1, r, i, v);
        tr[o] = merge(tr[2*o], tr[2*o+1]);
    }
    Node query(int o, int l, int r, int ql, int qr) {     // combined node for [ql, qr]
        if (ql <= l && r <= qr) return tr[o];
        int m = (l + r) / 2;
        if (qr <= m) return query(2*o, l, m, ql, qr);
        if (ql > m) return query(2*o+1, m+1, r, ql, qr);
        return merge(query(2*o, l, m, ql, qr), query(2*o+1, m+1, r, ql, qr));
    }
public:
    vector<int> resultArray(vector<int>& nums, int k, vector<vector<int>>& queries) {
        K = k; N = nums.size();
        tr.assign(4 * N, Node{});
        build(1, 0, N - 1, nums);
        vector<int> res;
        for (auto &q : queries) {
            update(1, 0, N - 1, q[0], q[1]);               // permanent point update
            // removing prefix [0,start) and some suffix leaves nums[start..j]: count prefixes of nums[start..]
            res.push_back(query(1, 0, N - 1, q[2], N - 1).cnt[q[3]]);
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, int k, vector<vector<int>> qs) {
    vector<int> r;
    for (auto &q : qs) {
        a[q[0]] = q[1]; int c = 0; long long p = 1;
        for (int j = q[2]; j < (int)a.size(); j++) { p = p * (a[j] % k) % k; if (p == q[3]) c++; }
        r.push_back(c);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; vector<vector<int>> q{{2,2,0,2},{3,3,3,0},{0,1,0,1}}; ok &= Solution().resultArray(a, 3, q) == vector<int>{2,2,2}; }
    { vector<int> a{1,2,4,8,16,32}; vector<vector<int>> q{{0,2,0,2},{0,2,0,1}}; ok &= Solution().resultArray(a, 4, q) == vector<int>{1,0}; }
    { vector<int> a{1,1,2,1,1}; vector<vector<int>> q{{2,1,0,1}}; ok &= Solution().resultArray(a, 2, q) == vector<int>{5}; }
    mt19937 rng(3525);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 9, k = 1 + rng() % 5; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 1000000000;
        vector<vector<int>> qs(10);
        for (auto &q : qs) q = {(int)(rng() % n), 1 + (int)(rng() % 20), (int)(rng() % n), (int)(rng() % k)};
        vector<int> b = a;
        if (Solution().resultArray(b, k, qs) != brute(a, k, qs)) { ok = false; cout << "FAIL 3525 brute\n"; }
    }
    cout << (ok ? "OK 3525" : "FAIL 3525") << "\n";
}
