// LC 2014 Longest Subsequence Repeated k Times
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // is seq repeated k times a subsequence of s? one greedy pass over s
    bool repeated(const string& s, const string& seq, int k) {
        int j = 0, done = 0;
        for (char c : s) {
            if (c == seq[j] && ++j == (int)seq.size()) { j = 0; if (++done == k) return true; }
        }
        return false;
    }
public:
    string longestSubsequenceRepeatedK(string s, int k) {
        vector<int> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        string letters;                                  // only letters appearing >= k times can be used
        for (int c = 25; c >= 0; c--) if (cnt[c] >= k) letters += char('a' + c);   // z..a order
        // BFS by length: every prefix of a valid answer is valid too, so extend valid strings only.
        // n < 8k means the answer has at most 7 letters, keeping the search small.
        string best = "";
        vector<string> level{""};
        while (!level.empty()) {
            vector<string> next;
            for (auto& cur : level)
                for (char c : letters) {
                    string cand = cur + c;
                    if (repeated(s, cand, k)) next.push_back(cand);
                }
            if (!next.empty()) best = *max_element(next.begin(), next.end());   // longest, then lexicographically largest
            level = next;
        }
        return best;
    }
};
// ---- tests ----
string brute(const string& s, int k) {
    int n = s.size(); set<string> subs;
    for (int mask = 1; mask < (1 << n); mask++) { string t; for (int i = 0; i < n; i++) if (mask >> i & 1) t += s[i]; if ((int)t.size() * k <= n) subs.insert(t); }
    string best = "";
    for (auto& t : subs) {
        string rep; for (int i = 0; i < k; i++) rep += t;
        size_t p = 0; for (char c : s) if (p < rep.size() && rep[p] == c) p++;
        if (p == rep.size() && (t.size() > best.size() || (t.size() == best.size() && t > best))) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().longestSubsequenceRepeatedK("letsleetcode", 2) == "let";
    ok &= Solution().longestSubsequenceRepeatedK("bb", 2) == "b";
    ok &= Solution().longestSubsequenceRepeatedK("ab", 2) == "";
    mt19937 rng(31);
    for (int it = 0; it < 300 && ok; it++) {
        int k = 2 + rng() % 3, n = 2 + rng() % 13, A = 1 + rng() % 4; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % A;
        if (Solution().longestSubsequenceRepeatedK(s, k) != brute(s, k)) { ok = false; cout << s << " " << k << "\n"; }
    }
    { string s; for (int i = 0; i < 2000; i++) s += char('a' + i % 7); ok &= Solution().longestSubsequenceRepeatedK(s, 285).size() == 7; }   // worst-ish case speed
    cout << (ok ? "OK 2014" : "FAIL 2014") << "\n";
}
