// LC 3403 Find the Lexicographically Largest String From the Box I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string answerString(string word, int numFriends) {
        if (numFriends == 1) return word;          // the only split is the whole word
        int n = word.size(), maxLen = n - (numFriends - 1);   // others need at least 1 char each
        string best;
        for (int i = 0; i < n; i++) {
            // from start i, longer is never worse (a prefix is smaller), so take the max allowed length
            string cand = word.substr(i, min(maxLen, n - i));
            if (cand > best) best = cand;
        }
        return best;
    }
};
// ---- tests ----
void splits(const string& w, int k, int pos, string& best) {   // brute: every split into k non-empty parts
    if (k == 1) { best = max(best, w.substr(pos)); return; }
    for (int len = 1; pos + len <= (int)w.size() - (k - 1); len++) {
        best = max(best, w.substr(pos, len));
        splits(w, k - 1, pos + len, best);
    }
}
int main() {
    bool ok = true;
    ok &= Solution().answerString("dbca", 2) == "dbc";
    ok &= Solution().answerString("gggg", 4) == "g";
    mt19937 rng(89);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9, k = 1 + rng() % n; string w(n, 'a'); for (auto& c : w) c = char('a' + rng() % 3);
        string b; splits(w, k, 0, b);
        if (Solution().answerString(w, k) != b) ok = false;
    }
    cout << (ok ? "OK 3403" : "FAIL 3403") << "\n";
}
