// LC 1033 Moving Stones Until Consecutive
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> numMovesStones(int a, int b, int c) {
        int s[3] = {a, b, c};
        sort(s, s + 3);
        int x = s[0], y = s[1], z = s[2];
        if (z - x == 2) return {0, 0};                         // already consecutive
        // min: 1 move if some pair is adjacent or has exactly one gap cell, else 2
        int mn = (y - x <= 2 || z - y <= 2) ? 1 : 2;
        // max: each move can shrink the empty cells between the ends by exactly one
        int mx = (y - x - 1) + (z - y - 1);
        return {mn, mx};
    }
};
// ---- tests ----
map<array<int, 3>, pair<int, int>> memo;   // state -> {min moves, max moves}
pair<int, int> brute(array<int, 3> s) {
    sort(s.begin(), s.end());
    if (s[2] - s[0] == 2) return {0, 0};
    if (memo.count(s)) return memo[s];
    int mn = INT_MAX, mx = 0;
    for (int k = s[0] + 1; k < s[2]; k++) {
        if (k == s[1]) continue;
        for (int end : {0, 2}) {
            array<int, 3> t = s; t[end] = k;
            auto r = brute(t); mn = min(mn, r.first + 1); mx = max(mx, r.second + 1);
        }
    }
    return memo[s] = {mn, mx};
}
int main() {
    bool ok = true;
    ok &= Solution().numMovesStones(1, 2, 5) == vector<int>({1, 2});
    ok &= Solution().numMovesStones(4, 3, 2) == vector<int>({0, 0});
    ok &= Solution().numMovesStones(3, 5, 1) == vector<int>({1, 2});
    for (int a = 1; a <= 14 && ok; a++) for (int b = 1; b <= 14; b++) for (int c = 1; c <= 14; c++) {
        if (a == b || b == c || a == c) continue;
        auto r = brute({a, b, c});
        if (Solution().numMovesStones(a, b, c) != vector<int>({r.first, r.second})) ok = false;
    }
    cout << (ok ? "OK 1033" : "FAIL 1033") << "\n";
}
