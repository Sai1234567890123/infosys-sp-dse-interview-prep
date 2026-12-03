// LC 3579 Minimum Steps to Convert String with Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // ops to turn s into t with swaps and replaces only
    static int fix(const string& s, const string& t) {
        int cnt[26][26] = {};
        int mism = 0;
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] != t[i]) { cnt[s[i] - 'a'][t[i] - 'a']++; mism++; }
        int swaps = 0;                          // a swap fixes a pair (x->y) and (y->x) at once
        for (int x = 0; x < 26; x++)
            for (int y = x + 1; y < 26; y++) swaps += min(cnt[x][y], cnt[y][x]);
        return mism - swaps;                    // other mismatches need one replace each
    }
public:
    int minOperations(string word1, string word2) {
        int n = word1.size();
        vector<int> dp(n + 1, INT_MAX);         // dp[i] = min ops for the first i characters
        dp[0] = 0;
        for (int i = 1; i <= n; i++)
            for (int j = 0; j < i; j++) {       // last piece is word1[j..i-1]
                string s = word1.substr(j, i - j), t = word2.substr(j, i - j);
                int c = fix(s, t);
                reverse(s.begin(), s.end());
                c = min(c, 1 + fix(s, t));      // or reverse the piece first (one extra op)
                dp[i] = min(dp[i], dp[j] + c);
            }
        return dp[n];
    }
};
// ---- tests ----
int bestSwaps(string& s, const string& t, int i) {   // try every set of disjoint swaps, then replace the rest
    int n = s.size();
    while (i < n && s[i] == '#') i++;
    if (i >= n) { return 0; }
    int best = INT_MAX;
    // leave i alone
    { char c = s[i]; s[i] = '#'; int extra = (c != t[i]); best = min(best, extra + bestSwaps(s, t, i + 1)); s[i] = c; }
    for (int j = i + 1; j < n; j++) if (s[j] != '#') {
        char a = s[i], b = s[j]; s[i] = '#'; s[j] = '#';
        int extra = 1 + (b != t[i]) + (a != t[j]);
        best = min(best, extra + bestSwaps(s, t, i + 1));
        s[i] = a; s[j] = b;
    }
    return best;
}
int bruteCost(string s, const string& t) {
    int c = bestSwaps(s, t, 0); reverse(s.begin(), s.end()); return min(c, 1 + bestSwaps(s, t, 0));
}
int brute(const string& a, const string& b) {
    int n = a.size(); vector<int> dp(n + 1, INT_MAX); dp[0] = 0;
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) dp[i] = min(dp[i], dp[j] + bruteCost(a.substr(j, i - j), b.substr(j, i - j)));
    return dp[n];
}
int main() {
    bool ok = true;
    ok &= Solution().minOperations("abcdf", "dacbe") == 4;
    ok &= Solution().minOperations("abceded", "baecfef") == 4;
    ok &= Solution().minOperations("abcdef", "fedabc") == 2;
    if (!ok) { cout << "FAIL 3579 examples\n"; return 0; }
    mt19937 rng(41);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 7; string a(n, 'a'), b(n, 'a');
        for (int i = 0; i < n; i++) a[i] = 'a' + rng() % 3, b[i] = 'a' + rng() % 3;
        if (Solution().minOperations(a, b) != brute(a, b)) { cout << "FAIL 3579 brute " << a << " " << b << "\n"; return 0; }
    }
    cout << "OK 3579\n";
}
