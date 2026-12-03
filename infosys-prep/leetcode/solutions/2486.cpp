// LC 2486 Append Characters to String to Make Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int appendCharacters(string s, string t) {
        int j = 0;   // length of the longest prefix of t that is a subsequence of s
        for (int i = 0; i < (int)s.size() && j < (int)t.size(); i++)
            if (s[i] == t[j]) j++;          // greedy: match the next needed char as early as possible
        return (int)t.size() - j;           // the unmatched suffix of t must be appended
    }
};
// ---- tests ----
bool isSub(const string& a, const string& s) {   // recursive subsequence check
    if (a.empty()) return true;
    if (s.empty()) return false;
    if (a[0] == s[0] && isSub(a.substr(1), s.substr(1))) return true;
    return isSub(a, s.substr(1));
}
int main() {
    bool ok = true;
    ok &= Solution().appendCharacters("coaching", "coding") == 4;
    ok &= Solution().appendCharacters("abcde", "a") == 0;
    ok &= Solution().appendCharacters("z", "abcde") == 5;
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        string s, t; int a = 1 + rng() % 8, b = 1 + rng() % 6;
        for (int i = 0; i < a; i++) s += char('a' + rng() % 3);
        for (int i = 0; i < b; i++) t += char('a' + rng() % 3);
        int want = b;   // smallest k such that the first b-k chars of t are a subsequence of s
        for (int k = 0; k <= b; k++) if (isSub(t.substr(0, b - k), s)) { want = k; break; }
        if (Solution().appendCharacters(s, t) != want) ok = false;
    }
    cout << (ok ? "OK 2486" : "FAIL 2486") << "\n";
}
