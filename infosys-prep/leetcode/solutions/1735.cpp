// LC 1735 Count Ways to Make Array With Product
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> waysToFillArray(vector<vector<int>>& queries) {
        const long long MOD = 1e9 + 7;
        const int MAXN = 10000 + 14;   // n - 1 + e with e <= 13
        // factorials for C(a, b) mod p
        vector<long long> f(MAXN + 1, 1), inv(MAXN + 1, 1);
        for (int i = 1; i <= MAXN; i++) f[i] = f[i - 1] * i % MOD;
        auto pw = [&](long long b, long long e) { long long r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; };
        inv[MAXN] = pw(f[MAXN], MOD - 2);
        for (int i = MAXN; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
        auto C = [&](int a, int b) { return f[a] * inv[b] % MOD * inv[a - b] % MOD; };
        vector<int> res;
        for (auto& q : queries) {
            int n = q[0], k = q[1];
            long long ways = 1;
            // each prime p^e of k: distribute e identical factors into n slots -> C(n - 1 + e, e)
            for (int p = 2; p * p <= k; p++) {
                int e = 0;
                while (k % p == 0) { k /= p; e++; }
                if (e) ways = ways * C(n - 1 + e, e) % MOD;
            }
            if (k > 1) ways = ways * n % MOD;   // leftover prime: C(n, 1) = n
            res.push_back((int)ways);
        }
        return res;
    }
};
// ---- tests ----
long long brute(int n, int k) {   // dp over positions: ways[v] = ways for the product so far to be v
    vector<long long> w(k + 1, 0); w[1] = 1;
    for (int i = 0; i < n; i++) {
        vector<long long> nw(k + 1, 0);
        for (int v = 1; v <= k; v++) if (w[v]) for (int d = 1; v * d <= k; d++) if (k % (v * d) == 0) nw[v * d] = (nw[v * d] + w[v]) % 1000000007;
        w = nw;
    }
    return w[k];
}
int main() {
    bool ok = true;
    vector<vector<int>> a = {{2,6},{5,1},{73,660}}, b = {{1,1},{2,2},{3,3},{4,4},{5,5}};
    if (Solution().waysToFillArray(a) != vector<int>{4,1,50734910}) { ok = false; cout << "FAIL 1735 ex1\n"; }
    if (Solution().waysToFillArray(b) != vector<int>{1,2,3,10,5}) { ok = false; cout << "FAIL 1735 ex2\n"; }
    mt19937 rng(33);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1, k = rng() % 200 + 1; vector<vector<int>> q = {{n, k}};
        if (brute(n, k) != Solution().waysToFillArray(q)[0]) { ok = false; cout << "FAIL 1735 brute\n"; }
    }
    if (ok) cout << "OK 1735\n";
}
