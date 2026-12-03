// LC 2029 Stone Game IX
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool stoneGameIX(vector<int>& stones) {
        int c[3] = {0, 0, 0};
        for (int s : stones) c[s % 3]++;      // only the value mod 3 matters
        // Multiples of 3 never change the sum mod 3; each one just passes the turn,
        // so only the parity of c[0] matters.
        if (c[0] % 2 == 0)
            // Alice starts with the rarer of residue 1/2; Bob is forced to follow and runs out first.
            return c[1] >= 1 && c[2] >= 1;
        // With an odd number of turn-passes the roles flip: Alice needs a big imbalance
        // so that Bob is the one forced to make the sum 0 (and not just run out of stones).
        return abs(c[1] - c[2]) > 2;
    }
};
// ---- tests ----
map<array<int, 5>, bool> memo;
bool aliceWins(int c0, int c1, int c2, int s, int turn) { // turn 0 = Alice to move
    if (c0 + c1 + c2 == 0) return false;          // no stones left: Bob wins
    array<int, 5> key = {c0, c1, c2, s, turn};
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    bool anyGood = false, allGood = true;          // from Alice's point of view
    int cnt[3] = {c0, c1, c2};
    for (int r = 0; r < 3; r++) if (cnt[r] > 0) {
        int ns = (s + r) % 3; bool res;
        if (ns == 0) res = (turn == 1);            // mover loses
        else { cnt[r]--; res = aliceWins(cnt[0], cnt[1], cnt[2], ns, 1 - turn); cnt[r]++; }
        anyGood |= res; allGood &= res;
    }
    return memo[key] = (turn == 0 ? anyGood : allGood);
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{2,1},{2},{5,1,2,4,3}}; vector<bool> out = {true, false, false};
    for (int i = 0; i < 3; i++) if (Solution().stoneGameIX(in[i]) != out[i]) { ok = false; cout << "FAIL 2029 ex" << i + 1 << "\n"; }
    for (int a = 0; a <= 7 && ok; a++) for (int b = 0; b <= 7; b++) for (int c = 0; c <= 7; c++) {
        if (a + b + c == 0) continue;
        vector<int> st; for (int i = 0; i < a; i++) st.push_back(3); for (int i = 0; i < b; i++) st.push_back(1); for (int i = 0; i < c; i++) st.push_back(2);
        if (Solution().stoneGameIX(st) != aliceWins(a, b, c, 0, 0)) { ok = false; cout << "FAIL 2029 brute " << a << b << c << "\n"; }
    }
    if (ok) cout << "OK 2029\n";
}
