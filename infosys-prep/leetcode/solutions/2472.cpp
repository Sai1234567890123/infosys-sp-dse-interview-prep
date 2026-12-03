// LC 2472 Maximum Number of Non-overlapping Palindrome Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isPal(const string& s, int l, int r) {         // s[l..r] inclusive
        while (l < r) if (s[l++] != s[r--]) return false;
        return true;
    }
public:
    int maxPalindromes(string s, int k) {
        int n = s.size();
        // dp[i] = best count using only s[0..i-1]
        // Only lengths k and k+1 matter: a longer palindrome contains a shorter one (length k or k+1,
        // same center) that ends earlier, which can only leave more room.
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            dp[i] = dp[i - 1];                                                  // s[i-1] not used
            if (i - k >= 0 && isPal(s, i - k, i - 1)) dp[i] = max(dp[i], dp[i - k] + 1);
            if (i - k - 1 >= 0 && isPal(s, i - k - 1, i - 1)) dp[i] = max(dp[i], dp[i - k - 1] + 1);
        }
        return dp[n];
    }
};
// ---- tests ----
// brute: dp over every palindrome of length >= k
int brute(const string& s, int k) {
    int n = s.size(); vector<int> dp(n + 1, 0);
    auto pal = [&](int l, int r) { string t = s.substr(l, r - l + 1); return t == string(t.rbegin(), t.rend()); };
    for (int i = 1; i <= n; i++) { dp[i] = dp[i - 1]; for (int j = 0; j + k <= i; j++) if (pal(j, i - 1)) dp[i] = max(dp[i], dp[j] + 1); }
    return dp[n];
}
int main() {
    bool ok = true;
    auto check = [&](string s, int k, int exp, const char* name) {
        int r = Solution().maxPalindromes(s, k); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check("abaccdbbd", 3, 2, "ex1");
    check("adbcda", 2, 0, "ex2");
    mt19937 rng(2472);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 14, k = 1 + rng() % n; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2 + (rng() % 4 == 0));
        check(s, k, brute(s, k), "brute");
    }
    cout << (ok ? "OK 2472" : "FAIL 2472") << "\n";
}
