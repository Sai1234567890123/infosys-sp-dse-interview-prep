// LC 2707 Extra Characters in a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minExtraChar(string s, vector<string>& dictionary) {
        unordered_set<string> dict(dictionary.begin(), dictionary.end());
        int n = s.size();
        vector<int> dp(n + 1, 0);                    // dp[i] = min extra chars in prefix s[0..i)
        for (int i = 1; i <= n; i++) {
            dp[i] = dp[i - 1] + 1;                   // option 1: s[i-1] is an extra char
            for (int j = 0; j < i; j++)              // option 2: s[j..i) is a dictionary word
                if (dict.count(s.substr(j, i - j))) dp[i] = min(dp[i], dp[j]);
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(const string &s, int i, const vector<string> &d) {
    if (i == (int)s.size()) return 0;
    int best = 1 + brute(s, i + 1, d);
    for (auto &w : d) if (s.compare(i, w.size(), w) == 0 && i + w.size() <= s.size()) best = min(best, brute(s, i + w.size(), d));
    return best;
}
int main() {
    bool ok = true;
    { vector<string> d{"leet","code","leetcode"}; ok &= Solution().minExtraChar("leetscode", d) == 1; }
    { vector<string> d{"hello","world"}; ok &= Solution().minExtraChar("sayhelloworld", d) == 3; }
    mt19937 rng(2707);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        set<string> st; int m = 1 + rng() % 4;
        for (int i = 0; i < m; i++) { string w; int l = 1 + rng() % 3; for (int j = 0; j < l; j++) w += char('a' + rng() % 3); st.insert(w); }
        vector<string> d(st.begin(), st.end());
        if (Solution().minExtraChar(s, d) != brute(s, 0, d)) { ok = false; cout << "FAIL 2707 brute\n"; }
    }
    cout << (ok ? "OK 2707" : "FAIL 2707") << "\n";
}
