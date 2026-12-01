// LC 2954 Count the Number of Infection Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    static long long pw(long long b, long long e) { long long r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
public:
    int numberOfSequence(int n, vector<int>& sick) {
        vector<long long> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        int total = n - sick.size();                   // people to infect
        long long ans = fact[total], denom = 1;
        int m = sick.size();
        // gaps: left end, interior gaps, right end
        int left = sick[0], right = n - 1 - sick[m - 1];
        denom = denom * fact[left] % MOD * fact[right] % MOD;   // ends spread one way only
        for (int i = 1; i < m; i++) {
            int L = sick[i] - sick[i - 1] - 1;
            if (L <= 0) continue;
            denom = denom * fact[L] % MOD;
            ans = ans * pw(2, L - 1) % MOD;            // each step (except last) picks left or right side
        }
        // interleave the gaps: total! / prod(L!)
        return ans * pw(denom, MOD - 2) % MOD;
    }
};
// ---- tests ----
long long brute(int n, vector<int> sick) {
    vector<bool> inf(n, false); for (int x : sick) inf[x] = true;
    function<long long()> go = [&]() -> long long {
        long long c = 0; bool any = false;
        for (int i = 0; i < n; i++) if (!inf[i] && ((i > 0 && inf[i - 1]) || (i + 1 < n && inf[i + 1]))) { any = true; inf[i] = true; c += go(); inf[i] = false; }
        return any ? c : 1;
    };
    return go();
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {0,4}, b = {1};
    ok &= s.numberOfSequence(5, a) == 4; ok &= s.numberOfSequence(4, b) == 3;
    mt19937 rng(21);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 8 + 2; vector<int> sick; for (int i = 0; i < n; i++) if (rng() % 3 == 0) sick.push_back(i);
        if (sick.empty()) sick.push_back(rng() % n);
        if ((int)sick.size() == n) sick.pop_back();
        if (s.numberOfSequence(n, sick) != brute(n, sick)) ok = false;
    }
    cout << (ok ? "OK 2954" : "FAIL 2954") << endl;
}
