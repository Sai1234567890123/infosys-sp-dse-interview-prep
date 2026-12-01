// LC 1707 Maximum XOR With an Element From Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<array<int,2>> trie;                         // binary trie, node 0 = root
    void insert(int x) {
        int u = 0;
        for (int b = 29; b >= 0; b--) {
            int c = x >> b & 1;
            if (!trie[u][c]) { trie[u][c] = trie.size(); trie.push_back({0, 0}); }
            u = trie[u][c];
        }
    }
    int best(int x) {                                  // max x ^ y over inserted y
        int u = 0, res = 0;
        for (int b = 29; b >= 0; b--) {
            int want = (x >> b & 1) ^ 1;               // prefer the opposite bit
            if (trie[u][want]) { res |= 1 << b; u = trie[u][want]; }
            else u = trie[u][want ^ 1];
        }
        return res;
    }
public:
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        sort(nums.begin(), nums.end());
        int q = queries.size();
        vector<int> order(q), ans(q);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][1] < queries[b][1]; });
        trie.assign(1, {0, 0});
        size_t p = 0;
        for (int qi : order) {                         // offline: answer queries by increasing limit m
            int x = queries[qi][0], m = queries[qi][1];
            while (p < nums.size() && nums[p] <= m) insert(nums[p++]);   // trie holds exactly nums <= m
            ans[qi] = p == 0 ? -1 : best(x);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int> &a, vector<vector<int>> &qs) {
    vector<int> r;
    for (auto &q : qs) { int b = -1; for (int v : a) if (v <= q[1]) b = max(b, v ^ q[0]); r.push_back(b); }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{0,1,2,3,4}; vector<vector<int>> q{{3,1},{1,3},{5,6}}; ok &= Solution().maximizeXor(a, q) == vector<int>{3,3,7}; }
    { vector<int> a{5,2,4,6,6,3}; vector<vector<int>> q{{12,4},{8,1},{6,3}}; ok &= Solution().maximizeXor(a, q) == vector<int>{15,-1,5}; }
    mt19937 rng(1707);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10, m = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 64;
        vector<vector<int>> q(m); for (auto &v : q) v = {(int)(rng() % 64), (int)(rng() % 64)};
        if (rng() % 10 == 0) q[0][1] = 1000000000;
        vector<int> b = a;
        if (Solution().maximizeXor(b, q) != brute(a, q)) { ok = false; cout << "FAIL 1707 brute\n"; }
    }
    cout << (ok ? "OK 1707" : "FAIL 1707") << "\n";
}
