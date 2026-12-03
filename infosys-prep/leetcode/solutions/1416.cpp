// LC 1416 Restore The Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfArrays(string s, int k) {
        const int MOD = 1e9 + 7;
        int n = s.size();
        vector<int> dp(n + 1, 0);   // dp[i] = ways to split the suffix s[i..]
        dp[n] = 1;
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] == '0') continue;               // no number may start with 0
            long long val = 0;
            for (int j = i; j < n; j++) {            // first number is s[i..j]
                val = val * 10 + (s[j] - '0');
                if (val > k) break;                  // at most 10 digits before this triggers
                dp[i] = (dp[i] + dp[j + 1]) % MOD;
            }
        }
        return dp[0];
    }
};
// ---- tests ----
long long brute(const string& s, size_t i, long long k) {
    if (i == s.size()) return 1;
    if (s[i] == '0') return 0;
    long long c = 0, v = 0;
    for (size_t j = i; j < s.size(); j++) { v = v * 10 + (s[j] - '0'); if (v > k) break; c += brute(s, j + 1, k); }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().numberOfArrays("1000", 10000) == 1;
    ok &= Solution().numberOfArrays("1000", 10) == 0;
    ok &= Solution().numberOfArrays("1317", 2000) == 8;
    mt19937 rng(29);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string s(1, char('1' + rng() % 9));
        for (int i = 1; i < n; i++) s += char(rng() % 3 == 0 ? '0' : '0' + rng() % 10);
        int k = 1 + rng() % (it % 2 ? 50 : 100000);
        if (Solution().numberOfArrays(s, k) != brute(s, 0, k)) ok = false;
    }
    { string s(100000, '1'); Solution().numberOfArrays(s, 1000000000); }
    cout << (ok ? "OK 1416" : "FAIL 1416") << "\n";
}
