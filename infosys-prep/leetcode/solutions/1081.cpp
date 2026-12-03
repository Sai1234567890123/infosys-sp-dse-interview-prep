// LC 1081 Smallest Subsequence of Distinct Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestSubsequence(string s) {
        int last[26];
        for (int i = 0; i < (int)s.size(); i++) last[s[i] - 'a'] = i;   // last position of each letter
        vector<bool> inStack(26, false);
        string st;                                                       // answer built as a stack
        for (int i = 0; i < (int)s.size(); i++) {
            char c = s[i];
            if (inStack[c - 'a']) continue;                              // already placed once
            // pop bigger letters that appear again later: we can take them afterwards
            while (!st.empty() && st.back() > c && last[st.back() - 'a'] > i) {
                inStack[st.back() - 'a'] = false;
                st.pop_back();
            }
            st.push_back(c);
            inStack[c - 'a'] = true;
        }
        return st;
    }
};
// ---- tests ----
string brute(const string& s) {
    int n = s.size(); set<char> need(s.begin(), s.end()); string best = "";
    for (int m = 1; m < (1 << n); m++) {
        string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i];
        if (t.size() != need.size() || set<char>(t.begin(), t.end()).size() != need.size()) continue;
        if (best.empty() || t < best) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().smallestSubsequence("bcabc") == "abc";
    ok &= Solution().smallestSubsequence("cbacdcbc") == "acdb";
    mt19937 rng(31);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 5);
        if (Solution().smallestSubsequence(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1081" : "FAIL 1081") << "\n";
}
