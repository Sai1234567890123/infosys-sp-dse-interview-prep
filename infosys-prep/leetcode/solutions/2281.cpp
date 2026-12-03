// LC 2281 Sum of Total Strength of Wizards
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int totalStrength(vector<int>& strength) {
        const long long MOD = 1e9 + 7;
        int n = strength.size();
        // left[i]: previous index with value < a[i]; right[i]: next index with value <= a[i]
        // (strict on one side so each subarray's minimum is owned by exactly one index)
        vector<int> left(n, -1), right(n, n), st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && strength[st.back()] >= strength[i]) { right[st.back()] = i; st.pop_back(); }
            left[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }
        // P[i] = a[0] + ... + a[i-1];  PP[i] = P[0] + ... + P[i-1]  (all mod)
        vector<long long> P(n + 1, 0), PP(n + 2, 0);
        for (int i = 0; i < n; i++) P[i + 1] = (P[i] + strength[i]) % MOD;
        for (int i = 0; i <= n; i++) PP[i + 1] = (PP[i] + P[i]) % MOD;
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            long long L = left[i], R = right[i];          // subarrays [l, r] with L < l <= i <= r < R
            // sum over l, r of (P[r+1] - P[l]) = (i-L) * sum P[i+1..R] - (R-i) * sum P[L+1..i]
            long long rightPart = (PP[R + 1] - PP[i + 1] + MOD) % MOD;   // P[i+1] + ... + P[R]
            long long leftPart = (PP[i + 1] - PP[L + 1] + MOD) % MOD;    // P[L+1] + ... + P[i]
            long long total = ((i - L) % MOD * rightPart % MOD - (R - i) % MOD * leftPart % MOD + MOD) % MOD;
            ans = (ans + strength[i] % MOD * total) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    long long ans = 0; const long long MOD = 1e9 + 7;
    for (size_t l = 0; l < a.size(); l++) { long long mn = LLONG_MAX, s = 0; for (size_t r = l; r < a.size(); r++) { mn = min(mn, (long long)a[r]); s += a[r]; ans = (ans + mn % MOD * (s % MOD)) % MOD; } }
    return ans;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,3,1,2},{5,4,6}}; vector<int> out = {44,213};
    for (int i = 0; i < 2; i++) if (Solution().totalStrength(in[i]) != out[i]) { ok = false; cout << "FAIL 2281 ex" << i + 1 << "\n"; }
    mt19937 rng(2281);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 30 + 1; vector<int> a(n); int V = it % 2 ? 5 : 1000000000;
        for (auto& x : a) x = rng() % V + 1;
        if (Solution().totalStrength(a) != brute(a)) { ok = false; cout << "FAIL 2281 brute\n"; }
    }
    if (ok) cout << "OK 2281\n";
}
