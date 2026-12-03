// LC 2842 Count K-Subsequences of a String With Maximum Beauty
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countKSubsequencesWithMaxBeauty(string s, int k) {
        const long long MOD = 1e9 + 7;
        vector<long long> f(26, 0);
        for (char c : s) f[c - 'a']++;
        vector<long long> v;
        for (long long x : f) if (x > 0) v.push_back(x);
        if (k > (int)v.size()) return 0;            // fewer than k distinct letters
        sort(v.rbegin(), v.rend());
        long long t = v[k - 1];                      // frequency of the weakest letter we must take
        int bigger = 0, equal = 0;
        long long ans = 1;
        for (long long x : v) {
            if (x > t) { bigger++; ans = ans * x % MOD; }   // forced letter: pick any of its x positions
            else if (x == t) equal++;
        }
        int need = k - bigger;                       // letters still to choose among the ties
        long long comb = 1;                          // C(equal, need), equal <= 26 so it is exact
        for (int i = 0; i < need; i++) comb = comb * (equal - i) / (i + 1);
        ans = ans * (comb % MOD) % MOD;
        for (int i = 0; i < need; i++) ans = ans * t % MOD;  // each tied letter: t position choices
        return (int)ans;
    }
};
// ---- tests ----
long long brute(const string& s, int k) {
    int n = s.size(); vector<int> f(26, 0); for (char c : s) f[c - 'a']++;
    int best = -1; long long cnt = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != k) continue;
        int used = 0, beauty = 0; bool okm = true;
        for (int i = 0; i < n; i++) if (mask >> i & 1) {
            int c = s[i] - 'a'; if (used >> c & 1) { okm = false; break; }
            used |= 1 << c; beauty += f[c];
        }
        if (!okm) continue;
        if (beauty > best) { best = beauty; cnt = 1; } else if (beauty == best) cnt++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    ok &= Solution().countKSubsequencesWithMaxBeauty("bcca", 2) == 4;
    ok &= Solution().countKSubsequencesWithMaxBeauty("abbcd", 4) == 2;
    mt19937 rng(3);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12, alpha = 1 + rng() % 6, k = 1 + rng() % n;
        string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % alpha;
        if (Solution().countKSubsequencesWithMaxBeauty(s, k) != brute(s, k)) { ok = false; cout << s << " " << k << "\n"; }
    }
    cout << (ok ? "OK 2842" : "FAIL 2842") << "\n";
}
