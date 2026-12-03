// LC 1041 Robot Bounded In Circle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isRobotBounded(string instructions) {
        int dx[4] = {0, 1, 0, -1}, dy[4] = {1, 0, -1, 0}; // N, E, S, W
        int x = 0, y = 0, dir = 0;
        for (char c : instructions) {
            if (c == 'G') { x += dx[dir]; y += dy[dir]; }
            else if (c == 'L') dir = (dir + 3) % 4;
            else dir = (dir + 1) % 4;
        }
        // Bounded if back at origin, or facing a new direction (then 4 rounds bring it back)
        return (x == 0 && y == 0) || dir != 0;
    }
};
// ---- tests ----
bool brute(const string& s) { // run 4 rounds and check we are home
    int dx[4] = {0,1,0,-1}, dy[4] = {1,0,-1,0}, x = 0, y = 0, d = 0;
    for (int r = 0; r < 4; r++) for (char c : s) { if (c == 'G') { x += dx[d]; y += dy[d]; } else if (c == 'L') d = (d + 3) % 4; else d = (d + 1) % 4; }
    return x == 0 && y == 0;
}
int main() {
    bool ok = true;
    if (Solution().isRobotBounded("GGLLGG") != true) { ok = false; cout << "FAIL 1041 ex1\n"; }
    if (Solution().isRobotBounded("GG") != false) { ok = false; cout << "FAIL 1041 ex2\n"; }
    if (Solution().isRobotBounded("GL") != true) { ok = false; cout << "FAIL 1041 ex3\n"; }
    mt19937 rng(3);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 1; string s; for (int i = 0; i < n; i++) s += "GLR"[rng() % 3];
        if (Solution().isRobotBounded(s) != brute(s)) { ok = false; cout << "FAIL 1041 brute " << s << "\n"; break; }
    }
    if (ok) cout << "OK 1041\n";
}
