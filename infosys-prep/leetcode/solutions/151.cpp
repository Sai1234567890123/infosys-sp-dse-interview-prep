// LC 151 Reverse Words in a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string reverseWords(string s) {
        // In place: reverse the whole string, then reverse each word while compacting spaces.
        reverse(s.begin(), s.end());
        int n = s.size(), w = 0;                    // w = write position
        for (int i = 0; i < n; ) {
            if (s[i] == ' ') { i++; continue; }     // skip runs of spaces
            if (w > 0) s[w++] = ' ';                // one space between words
            int start = w;
            while (i < n && s[i] != ' ') s[w++] = s[i++];  // copy the word
            reverse(s.begin() + start, s.begin() + w);     // word was backwards
        }
        s.resize(w);                                // drop leftover characters
        return s;
    }
};
// ---- tests ----
string brute(const string& s) {
    istringstream in(s); vector<string> v; string t;
    while (in >> t) v.push_back(t);
    string r;
    for (int i = (int)v.size() - 1; i >= 0; i--) { if (!r.empty()) r += ' '; r += v[i]; }
    return r;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string exp) {
        string got = Solution().reverseWords(s);
        if (got != exp) { ok = false; cout << "FAIL 151 [" << s << "] got [" << got << "] exp [" << exp << "]\n"; }
    };
    chk("the sky is blue", "blue is sky the");
    chk("  hello world  ", "world hello");
    chk("a good   example", "example good a");
    mt19937 rng(11);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; string s;
        for (int i = 0; i < n; i++) { int r = rng() % 3; s += r == 0 ? ' ' : char('a' + rng() % 3); }
        if (s.find_first_not_of(' ') == string::npos) s += 'x';
        chk(s, brute(s));
    }
    cout << (ok ? "OK 151" : "FAIL 151") << "\n";
}
