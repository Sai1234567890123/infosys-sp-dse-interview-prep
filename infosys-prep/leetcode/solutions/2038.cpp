// LC 2038 Remove Colored Pieces if Both Neighbors are the Same Color
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool winnerOfGame(string colors) {
        int aMoves = 0, bMoves = 0;
        // a removable piece is the middle of a run of three equal letters;
        // removing one never creates or destroys moves for the other player
        for (int i = 1; i + 1 < (int)colors.size(); i++)
            if (colors[i - 1] == colors[i] && colors[i] == colors[i + 1]) {
                if (colors[i] == 'A') aMoves++;
                else bMoves++;
            }
        return aMoves > bMoves;   // Alice moves first, so she needs strictly more moves
    }
};
// ---- tests ----
map<pair<string, int>, bool> memo;
bool wins(const string& s, int turn) {   // does the player to move win?
    auto key = make_pair(s, turn);
    if (memo.count(key)) return memo[key];
    char c = turn == 0 ? 'A' : 'B'; bool res = false;
    for (int i = 1; i + 1 < (int)s.size() && !res; i++)
        if (s[i] == c && s[i - 1] == c && s[i + 1] == c) { string t = s.substr(0, i) + s.substr(i + 1); if (!wins(t, 1 - turn)) res = true; }
    return memo[key] = res;
}
int main() {
    bool ok = true;
    ok &= Solution().winnerOfGame("AAABABB") == true;
    ok &= Solution().winnerOfGame("AA") == false;
    ok &= Solution().winnerOfGame("ABBBBBBBAAA") == false;
    mt19937 rng(47);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += "AB"[rng() % 2];
        if (Solution().winnerOfGame(s) != wins(s, 0)) ok = false;
    }
    cout << (ok ? "OK 2038" : "FAIL 2038") << "\n";
}
