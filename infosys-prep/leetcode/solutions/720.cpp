// LC 720 Longest Word in Dictionary
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string longestWord(vector<string>& words) {
        sort(words.begin(), words.end());         // shorter prefixes come before their extensions
        unordered_set<string> built;              // words buildable one letter at a time
        string best = "";
        for (const string& w : words) {
            if (w.size() == 1 || built.count(w.substr(0, w.size() - 1))) {
                built.insert(w);
                // longer wins; equal length keeps the earlier (lexicographically smaller) one
                if (w.size() > best.size()) best = w;
            }
        }
        return best;
    }
};
// ---- tests ----
string brute(vector<string> ws) {
    set<string> s(ws.begin(), ws.end()); string best = "";
    for (auto &w : ws) {
        bool good = true; for (size_t k = 1; k <= w.size(); k++) if (!s.count(w.substr(0, k))) good = false;
        if (good && (w.size() > best.size() || (w.size() == best.size() && w < best))) best = w;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<string> a{"w","wo","wor","worl","world"}; ok &= Solution().longestWord(a) == "world"; }
    { vector<string> a{"a","banana","app","appl","ap","apply","apple"}; ok &= Solution().longestWord(a) == "apple"; }
    mt19937 rng(720);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<string> a(n);
        for (auto &w : a) { int L = 1 + rng() % 4; w = ""; for (int k = 0; k < L; k++) w += char('a' + rng() % 2); }
        string exp = brute(a); if (Solution().longestWord(a) != exp) ok = false;
    }
    cout << (ok ? "OK 720" : "FAIL 720") << "\n";
}
