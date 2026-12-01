// LC 1510 Stone Game IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool winnerSquareGame(int n) {
        // win[i] = player to move with i stones wins
        vector<char> win(n + 1, 0);
        for (int i = 1; i <= n; i++)
            for (int s = 1; s * s <= i; s++)
                if (!win[i - s * s]) { win[i] = 1; break; }   // move to a losing state for the opponent
        return win[n];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<int,bool>> tc = {{1,true},{2,false},{4,true},{7,false},{17,false}};
    for (auto [n, e] : tc) if (Solution().winnerSquareGame(n) != e) { ok = false; cout << "FAIL 1510 n=" << n << "\n"; }
    if (ok) cout << "OK 1510\n";
}
