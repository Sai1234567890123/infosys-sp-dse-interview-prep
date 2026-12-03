// LC 3227 Vowels Game in a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool doesAliceWin(string s) {
        // Alice wins iff the string has at least one vowel:
        // odd count -> she removes everything; even count -> she leaves exactly one vowel,
        // Bob cannot remove it, and Alice takes the rest next turn.
        for (char c : s)
            if (string("aeiou").find(c) != string::npos) return true;
        return false;
    }
};
// ---- tests ----
map<pair<string,int>, bool> memo;
bool isV(char c) { return string("aeiou").find(c) != string::npos; }
bool wins(const string& s, int turn) {   // turn 0 = Alice (odd vowels), 1 = Bob (even vowels)
    auto key = make_pair(s, turn);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    bool res = false; int n = s.size();
    for (int i = 0; i < n && !res; i++) {
        int v = 0;
        for (int j = i; j < n && !res; j++) {
            v += isV(s[j]);
            if ((v % 2 == 1) == (turn == 0))
                if (!wins(s.substr(0, i) + s.substr(j + 1), 1 - turn)) res = true;
        }
    }
    return memo[key] = res;
}
int main() {
    bool ok = true;
    ok &= Solution().doesAliceWin("leetcoder") == true;
    ok &= Solution().doesAliceWin("bbcd") == false;
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; string s; for (int i = 0; i < n; i++) s += "ab"[rng() % 2];
        if (Solution().doesAliceWin(s) != wins(s, 0)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 3227" : "FAIL 3227") << "\n";
}
