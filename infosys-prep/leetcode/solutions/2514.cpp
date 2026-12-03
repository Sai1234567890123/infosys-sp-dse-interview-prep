// LC 2514 Count Anagrams
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countAnagrams(string s) {
        const long long MOD = 1e9 + 7;
        int n = s.size();
        auto power = [&](long long b, long long e) {
            long long r = 1; b %= MOD;
            for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD;
            return r;
        };
        vector<long long> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        long long ans = 1;
        int cnt[26] = {0}, len = 0;
        // words are independent, so multiply the count for each word:
        // distinct permutations of a word = len! / (c_a! * c_b! * ...)
        for (int i = 0; i <= n; i++) {
            if (i == n || s[i] == ' ') {
                long long denom = 1;
                for (int c = 0; c < 26; c++) denom = denom * fact[cnt[c]] % MOD;
                ans = ans * fact[len] % MOD * power(denom, MOD - 2) % MOD;   // divide via Fermat inverse
                memset(cnt, 0, sizeof cnt); len = 0;
            } else { cnt[s[i] - 'a']++; len++; }
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const string& s) { // count distinct permutations of each word by enumeration
    long long ans = 1; stringstream ss(s); string w;
    while (ss >> w) { sort(w.begin(), w.end()); long long c = 0; do c++; while (next_permutation(w.begin(), w.end())); ans *= c; }
    return ans % 1000000007;
}
int main() {
    bool ok = true;
    if (Solution().countAnagrams("too hot") != 18) { ok = false; cout << "FAIL 2514 ex1\n"; }
    if (Solution().countAnagrams("aa") != 1) { ok = false; cout << "FAIL 2514 ex2\n"; }
    mt19937 rng(11);
    for (int t = 0; t < 300 && ok; t++) {
        int w = rng() % 3 + 1; string s;
        for (int i = 0; i < w; i++) { if (i) s += ' '; int L = rng() % 7 + 1; for (int j = 0; j < L; j++) s += 'a' + rng() % 3; }
        if (Solution().countAnagrams(s) != brute(s)) { ok = false; cout << "FAIL 2514 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 2514\n";
}
