// LC 3165 Maximum Sum of Subsequence With Non-adjacent Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // For a segment: f[a][b] = best sum where a = 1 lets us use the first element, b = 1 the last
    // (a = 0 / b = 0 means that end element is forbidden).
    struct Node { long long f[2][2]; };
    vector<Node> t;
    int n;
    static Node leaf(int x) { Node r; r.f[0][0] = r.f[0][1] = r.f[1][0] = 0; r.f[1][1] = max(0, x); return r; }
    static Node merge(const Node& L, const Node& R) {
        Node r;
        for (int a = 0; a < 2; a++)
            for (int b = 0; b < 2; b++)
                // L's last and R's first are adjacent: they cannot both be used
                r.f[a][b] = max(L.f[a][0] + R.f[1][b], L.f[a][1] + R.f[0][b]);
        return r;
    }
    void build(int node, int l, int r, vector<int>& a) {
        if (l == r) { t[node] = leaf(a[l]); return; }
        int m = (l + r) / 2;
        build(2 * node, l, m, a); build(2 * node + 1, m + 1, r, a);
        t[node] = merge(t[2 * node], t[2 * node + 1]);
    }
    void update(int node, int l, int r, int pos, int x) {
        if (l == r) { t[node] = leaf(x); return; }
        int m = (l + r) / 2;
        if (pos <= m) update(2 * node, l, m, pos, x); else update(2 * node + 1, m + 1, r, pos, x);
        t[node] = merge(t[2 * node], t[2 * node + 1]);
    }
public:
    int maximumSumSubsequence(vector<int>& nums, vector<vector<int>>& queries) {
        const long long MOD = 1e9 + 7;
        n = nums.size(); t.assign(4 * n, Node());
        build(1, 0, n - 1, nums);
        long long ans = 0;
        for (auto& q : queries) {
            update(1, 0, n - 1, q[0], q[1]);
            ans = (ans + t[1].f[1][1]) % MOD;          // whole array, both ends allowed
        }
        return (int)ans;
    }
};
// ---- tests ----
long long bruteOne(vector<int>& a) { long long take = 0, skip = 0; for (int x : a) { long long nt = skip + x; skip = max(skip, take); take = nt; } return max(take, skip); }
int main() {
    bool ok = true;
    { vector<int> a = {3,5,9}; vector<vector<int>> q = {{1,-2},{0,-3}}; if (Solution().maximumSumSubsequence(a, q) != 21) { ok = false; cout << "FAIL 3165 ex1\n"; } }
    { vector<int> a = {0,-1}; vector<vector<int>> q = {{0,-5}}; if (Solution().maximumSumSubsequence(a, q) != 0) { ok = false; cout << "FAIL 3165 ex2\n"; } }
    mt19937 rng(33);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        vector<vector<int>> q; int Q = rng() % 10 + 1; for (int i = 0; i < Q; i++) q.push_back({(int)(rng() % n), (int)(rng() % 21) - 10});
        vector<int> b = a; long long exp = 0; for (auto& qq : q) { b[qq[0]] = qq[1]; exp = (exp + bruteOne(b)) % 1000000007; }
        if (Solution().maximumSumSubsequence(a, q) != exp) { ok = false; cout << "FAIL 3165 brute\n"; }
    }
    if (ok) cout << "OK 3165\n";
}
