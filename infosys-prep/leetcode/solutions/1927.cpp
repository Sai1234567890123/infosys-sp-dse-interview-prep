// LC 1927 Sum Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool sumGame(string num) {
        int n = num.size(), half = n / 2;
        int diff = 0, lq = 0, rq = 0;          // diff = leftSum - rightSum
        for (int i = 0; i < n; i++) {
            if (num[i] == '?') (i < half ? lq : rq)++;
            else diff += (i < half ? 1 : -1) * (num[i] - '0');
        }
        if ((lq + rq) % 2 == 1) return true;   // Alice makes the last move and can always break equality
        // Bob can mirror (answer 9-x on the other side) only if each extra '?' pair supplies exactly 9
        return 2 * diff != 9 * (rq - lq);
    }
};
// ---- tests ----
map<tuple<int,int,int,int>, bool> memo;
bool aliceWins(int diff, int lq, int rq, int turn) {   // brute minimax over (diff, ?s left, ?s right)
    if (lq == 0 && rq == 0) return diff != 0;
    auto key = make_tuple(diff, lq, rq, turn);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    bool res = (turn == 1) ? true : false;
    bool anyWin = false, allWin = true;
    for (int side = 0; side < 2; side++) {
        if (side == 0 && lq == 0) continue;
        if (side == 1 && rq == 0) continue;
        for (int d = 0; d <= 9; d++) {
            bool w = side == 0 ? aliceWins(diff + d, lq - 1, rq, 1 - turn) : aliceWins(diff - d, lq, rq - 1, 1 - turn);
            anyWin |= w; allWin &= w;
        }
    }
    res = (turn == 0) ? anyWin : allWin;       // turn 0 = Alice
    return memo[key] = res;
}
int main() {
    bool ok = true;
    ok &= Solution().sumGame("5023") == false;
    ok &= Solution().sumGame("25??") == true;
    ok &= Solution().sumGame("?3295???") == false;
    mt19937 rng(17);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 2 * (1 + rng() % 4); string s(n, '0');
        for (auto& c : s) c = (rng() % 3 == 0) ? '?' : char('0' + rng() % 10);
        int diff = 0, lq = 0, rq = 0;
        for (int i = 0; i < n; i++) { if (s[i] == '?') (i < n / 2 ? lq : rq)++; else diff += (i < n / 2 ? 1 : -1) * (s[i] - '0'); }
        if (Solution().sumGame(s) != aliceWins(diff, lq, rq, 0)) ok = false;
    }
    cout << (ok ? "OK 1927" : "FAIL 1927") << "\n";
}
