// LC 2211 Count Collisions on a Road
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countCollisions(string directions) {
        int n = directions.size(), l = 0, r = n - 1;
        while (l < n && directions[l] == 'L') l++;   // leading L cars drive away forever
        while (r >= 0 && directions[r] == 'R') r--;  // trailing R cars drive away forever
        int cnt = 0;
        for (int i = l; i <= r; i++) cnt += (directions[i] != 'S');  // every other moving car stops once (+1 each)
        return cnt;
    }
};
// ---- tests ----
// event simulation in half-steps: positions are 2*i, moving cars move 1 per half-step
int brute(const string& d) {
    int n = d.size();
    vector<int> pos(n), dir(n);
    for (int i = 0; i < n; i++) { pos[i] = 2 * i; dir[i] = d[i] == 'L' ? -1 : d[i] == 'R' ? 1 : 0; }
    int col = 0;
    for (int step = 0; step < 4 * n + 4; step++) {
        for (int i = 0; i < n; i++) pos[i] += dir[i];
        map<int, vector<int>> at;
        for (int i = 0; i < n; i++) at[pos[i]].push_back(i);
        for (auto& [p, v] : at) if (v.size() > 1) {
            int moving = 0; for (int i : v) moving += dir[i] != 0;
            col += (moving == (int)v.size()) ? 2 : moving;
            for (int i : v) dir[i] = 0;
        }
    }
    return col;
}
int main() {
    bool ok = true;
    if (Solution().countCollisions("RLRSLL") != 5) { ok = false; cout << "FAIL 2211 ex1\n"; }
    if (Solution().countCollisions("LLRR") != 0) { ok = false; cout << "FAIL 2211 ex2\n"; }
    mt19937 rng(5);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 10 + 1; string s;
        for (int i = 0; i < n; i++) s += "LRS"[rng() % 3];
        if (brute(s) != Solution().countCollisions(s)) { ok = false; cout << "FAIL 2211 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 2211\n";
}
