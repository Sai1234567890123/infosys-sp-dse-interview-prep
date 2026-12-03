// LC 2569 Handling Sum Queries After Update
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // segment tree over nums1: cnt = number of ones in the node, flip = pending lazy flip
    vector<int> cnt, len;
    vector<char> flip;
    void build(int node, int l, int r, vector<int>& a) {
        len[node] = r - l + 1;
        if (l == r) { cnt[node] = a[l]; return; }
        int m = (l + r) / 2;
        build(2 * node, l, m, a); build(2 * node + 1, m + 1, r, a);
        cnt[node] = cnt[2 * node] + cnt[2 * node + 1];
    }
    void apply(int node) { cnt[node] = len[node] - cnt[node]; flip[node] ^= 1; }  // flipping turns ones into zeros
    void update(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(node); return; }
        if (flip[node]) { apply(2 * node); apply(2 * node + 1); flip[node] = 0; }  // push down
        int m = (l + r) / 2;
        update(2 * node, l, m, ql, qr); update(2 * node + 1, m + 1, r, ql, qr);
        cnt[node] = cnt[2 * node] + cnt[2 * node + 1];
    }
public:
    vector<long long> handleQuery(vector<int>& nums1, vector<int>& nums2, vector<vector<int>>& queries) {
        int n = nums1.size();
        cnt.assign(4 * n, 0); len.assign(4 * n, 0); flip.assign(4 * n, 0);
        build(1, 0, n - 1, nums1);
        long long sum = accumulate(nums2.begin(), nums2.end(), 0LL);  // only the total of nums2 matters
        vector<long long> res;
        for (auto& q : queries) {
            if (q[0] == 1) update(1, 0, n - 1, q[1], q[2]);
            else if (q[0] == 2) sum += (long long)q[1] * cnt[1];  // every 1 in nums1 adds p
            else res.push_back(sum);
        }
        return res;
    }
};
// ---- tests ----
vector<long long> brute(vector<int> a, vector<int> b, vector<vector<int>>& qs) {
    vector<long long> bb(b.begin(), b.end()), res;
    for (auto& q : qs) {
        if (q[0] == 1) for (int i = q[1]; i <= q[2]; i++) a[i] ^= 1;
        else if (q[0] == 2) for (size_t i = 0; i < a.size(); i++) bb[i] += (long long)a[i] * q[1];
        else res.push_back(accumulate(bb.begin(), bb.end(), 0LL));
    }
    return res;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {1,0,1}, b = {0,0,0}; vector<vector<int>> q = {{1,1,1},{2,1,0},{3,0,0}};
        if (Solution().handleQuery(a, b, q) != vector<long long>{3}) { ok = false; cout << "FAIL 2569 ex1\n"; }
    }
    {
        vector<int> a = {1}, b = {5}; vector<vector<int>> q = {{2,0,0},{3,0,0}};
        if (Solution().handleQuery(a, b, q) != vector<long long>{5}) { ok = false; cout << "FAIL 2569 ex2\n"; }
    }
    mt19937 rng(2);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 2; b[i] = rng() % 1000000000; }
        vector<vector<int>> qs;
        for (int k = 0; k < 20; k++) {
            int ty = rng() % 3 + 1, l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
            if (ty == 1) qs.push_back({1, l, r}); else if (ty == 2) qs.push_back({2, (int)(rng() % 1000001), 0}); else qs.push_back({3, 0, 0});
        }
        if (brute(a, b, qs) != Solution().handleQuery(a, b, qs)) { ok = false; cout << "FAIL 2569 brute\n"; }
    }
    if (ok) cout << "OK 2569\n";
}
