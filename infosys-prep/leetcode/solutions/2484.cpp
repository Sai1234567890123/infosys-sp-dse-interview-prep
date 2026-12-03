// LC 2484 Count Palindromic Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPalindromes(string s) {
        const long long MOD = 1e9 + 7;
        int n = s.size();
        // a length-5 palindrome is  a b c b a : count pairs "ab" left of the middle and "ba" right of it
        // pre[i][a*10+b] = index pairs reading "ab" inside s[0..i-1]
        // suf[i][a*10+b] = index pairs reading "ba" inside s[i..n-1]  (the mirror of "ab")
        vector<array<long long, 100>> pre(n + 1), suf(n + 1);   // value-initialised to 0
        array<long long, 10> cnt{};
        for (int i = 0; i < n; i++) {
            int d = s[i] - '0';
            pre[i + 1] = pre[i];
            for (int a = 0; a < 10; a++) pre[i + 1][a * 10 + d] = (pre[i + 1][a * 10 + d] + cnt[a]) % MOD;
            cnt[d]++;
        }
        cnt.fill(0);
        for (int i = n - 1; i >= 0; i--) {
            int d = s[i] - '0';
            suf[i] = suf[i + 1];
            for (int a = 0; a < 10; a++) suf[i][a * 10 + d] = (suf[i][a * 10 + d] + cnt[a]) % MOD;   // d is the 'b', an 'a' lies to its right
            cnt[d]++;
        }
        long long ans = 0;
        for (int m = 2; m + 2 < n; m++)              // s[m] is the middle character
            for (int ab = 0; ab < 100; ab++)
                ans = (ans + pre[m][ab] * suf[m + 1][ab]) % MOD;   // "ab" before, mirrored "ba" after
        return ans;
    }
};
// ---- tests ----
long long brute(const string& s) {
    int n = s.size(); long long c = 0;
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) for (int m = b + 1; m < n; m++)
        for (int d = m + 1; d < n; d++) for (int e = d + 1; e < n; e++)
            if (s[a] == s[e] && s[b] == s[d]) c++;
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().countPalindromes("103301") == 2;
    ok &= Solution().countPalindromes("0000000") == 21;
    ok &= Solution().countPalindromes("9999900000") == 2;
    if (!ok) { cout << "FAIL 2484 examples\n"; return 0; }
    mt19937 rng(97);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 14, k = 1 + rng() % 4; string s(n, '0'); for (auto& c : s) c = '0' + rng() % k;
        if (Solution().countPalindromes(s) != brute(s)) { cout << "FAIL 2484 brute\n"; return 0; }
    }
    cout << "OK 2484\n";
}
