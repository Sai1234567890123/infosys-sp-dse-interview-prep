// LC 139 Word Break
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = s.size(), maxLen = 0;
        for (auto& w : wordDict) maxLen = max(maxLen, (int)w.size());
        vector<char> dp(n + 1, 0);           // dp[i] = s[0..i) can be segmented
        dp[0] = 1;
        for (int i = 1; i <= n; i++)
            for (int len = 1; len <= maxLen && len <= i && !dp[i]; len++)   // last word = s[i-len..i)
                if (dp[i - len] && dict.count(s.substr(i - len, len))) dp[i] = 1;
        return dp[n];
    }
};
// ---- tests ----
bool brute(const string& s, vector<string>& d) {
    if (s.empty()) return true;
    for (auto& w : d) if (s.compare(0, w.size(), w) == 0 && brute(s.substr(w.size()), d)) return true;
    return false;
}
int main() {
    Solution sol; bool ok = true;
    vector<string> a = {"leet","code"}, b = {"apple","pen"}, c = {"cats","dog","sand","and","cat"};
    ok &= sol.wordBreak("leetcode", a) == true;
    ok &= sol.wordBreak("applepenapple", b) == true;
    ok &= sol.wordBreak("catsandog", c) == false;
    mt19937 rng(139);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 2;
        set<string> ws; int m = rng() % 4 + 1; while ((int)ws.size() < m) { string w; int l = rng() % 3 + 1; for (int i = 0; i < l; i++) w += 'a' + rng() % 2; ws.insert(w); }
        vector<string> d(ws.begin(), ws.end());
        if (sol.wordBreak(s, d) != brute(s, d)) ok = false;
    }
    puts(ok ? "OK 139" : "FAIL 139");
}
