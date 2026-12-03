// LC 3295 Report Spam Message
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool reportSpam(vector<string>& message, vector<string>& bannedWords) {
        unordered_set<string> banned(bannedWords.begin(), bannedWords.end());   // O(1) average lookups
        int hits = 0;
        for (auto &w : message)
            if (banned.count(w) && ++hits >= 2) return true;   // two matching words (repeats count) -> spam
        return false;
    }
};
// ---- tests ----
bool brute(vector<string> m, vector<string> b) {
    int c = 0;
    for (auto &w : m) if (find(b.begin(), b.end(), w) != b.end()) c++;
    return c >= 2;
}
int main() {
    bool ok = true;
    { vector<string> m{"hello","world","leetcode"}, b{"world","hello"}; ok &= Solution().reportSpam(m, b) == true; }
    { vector<string> m{"hello","programming","fun"}, b{"world","programming","leetcode"}; ok &= Solution().reportSpam(m, b) == false; }
    mt19937 rng(3295);
    vector<string> words{"a","b","c","ab","ba","abc","x"};
    for (int it = 0; it < 500 && ok; it++) {
        vector<string> m(1 + rng() % 5), b(1 + rng() % 4);
        for (auto &w : m) w = words[rng() % words.size()];
        for (auto &w : b) w = words[rng() % words.size()];
        if (Solution().reportSpam(m, b) != brute(m, b)) { ok = false; cout << "FAIL 3295 brute\n"; }
    }
    cout << (ok ? "OK 3295" : "FAIL 3295") << "\n";
}
