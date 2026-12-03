// LC 316 Remove Duplicate Letters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string removeDuplicateLetters(string s) {
        vector<int> last(26, -1);
        for (int i = 0; i < (int)s.size(); i++) last[s[i] - 'a'] = i;   // last occurrence
        vector<bool> inStack(26, false);
        string st;                                   // the answer built as a stack
        for (int i = 0; i < (int)s.size(); i++) {
            char c = s[i];
            if (inStack[c - 'a']) continue;          // already placed at a better spot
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
string brute(string s) {
    int n = s.size(); set<char> all(s.begin(), s.end()); string best = "~";
    for (int m = 0; m < (1 << n); m++) {
        string t; for (int i = 0; i < n; i++) if (m >> i & 1) t += s[i];
        set<char> ts(t.begin(), t.end());
        if (ts.size() == t.size() && ts == all) best = min(best, t);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().removeDuplicateLetters("bcabc") == "abc";
    ok &= Solution().removeDuplicateLetters("cbacdcbc") == "acdb";
    mt19937 rng(43);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 4);
        if (Solution().removeDuplicateLetters(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 316" : "FAIL 316") << "\n";
}
