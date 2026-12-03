// LC 464 Can I Win
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int M, T;
    vector<char> memo;   // 0 = unknown, 1 = win, 2 = lose (for the player to move)
    bool win(int used, int total) {
        char& m = memo[used];
        if (m) return m == 1;
        bool res = false;
        for (int i = 1; i <= M && !res; i++) {
            if (used >> (i - 1) & 1) continue;
            // pick i: win immediately, or leave the opponent in a losing state
            if (total + i >= T || !win(used | 1 << (i - 1), total + i)) res = true;
        }
        m = res ? 1 : 2;
        return res;
    }
public:
    bool canIWin(int maxChoosableInteger, int desiredTotal) {
        M = maxChoosableInteger; T = desiredTotal;
        if (T <= 0) return true;
        if (M * (M + 1) / 2 < T) return false;   // even all numbers cannot reach the total
        memo.assign(1 << M, 0);                  // total is determined by the used set
        return win(0, 0);
    }
};
// ---- tests ----
bool brute(int M, int T, int used, int total) {
    for (int i = 1; i <= M; i++) if (!(used >> (i - 1) & 1))
        if (total + i >= T || !brute(M, T, used | 1 << (i - 1), total + i)) return true;
    return false;
}
int main() {
    bool ok = true;
    if (Solution().canIWin(10, 11) != false) { ok = false; cout << "FAIL 464 ex1\n"; }
    if (Solution().canIWin(10, 0) != true) { ok = false; cout << "FAIL 464 ex2\n"; }
    if (Solution().canIWin(10, 1) != true) { ok = false; cout << "FAIL 464 ex3\n"; }
    for (int M = 1; M <= 7; M++) for (int T = 1; T <= 30; T++) {
        bool exp = M * (M + 1) / 2 < T ? false : brute(M, T, 0, 0);
        if (Solution().canIWin(M, T) != exp) { ok = false; cout << "FAIL 464 brute " << M << " " << T << "\n"; }
    }
    if (ok) cout << "OK 464\n";
}
