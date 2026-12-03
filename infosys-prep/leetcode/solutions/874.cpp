// LC 874 Walking Robot Simulation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int robotSim(vector<int>& commands, vector<vector<int>>& obstacles) {
        auto key = [](long long x, long long y) { return (x + 40000) * 100000 + (y + 40000); };
        unordered_set<long long> blocked;
        for (auto& o : obstacles) blocked.insert(key(o[0], o[1]));
        int dx[4] = {0, 1, 0, -1}, dy[4] = {1, 0, -1, 0}; // N, E, S, W
        int x = 0, y = 0, dir = 0, best = 0;
        for (int c : commands) {
            if (c == -2) dir = (dir + 3) % 4;          // turn left
            else if (c == -1) dir = (dir + 1) % 4;     // turn right
            else {
                for (int s = 0; s < c; s++) {          // step one unit at a time
                    int nx = x + dx[dir], ny = y + dy[dir];
                    if (blocked.count(key(nx, ny))) break;
                    x = nx; y = ny;
                }
                best = max(best, x * x + y * y);       // max distance, not the final one
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& cmd, const vector<vector<int>>& obs) {
    int dx[4] = {0,1,0,-1}, dy[4] = {1,0,-1,0}, x = 0, y = 0, d = 0, best = 0;
    for (int c : cmd) {
        if (c == -2) d = (d + 3) % 4; else if (c == -1) d = (d + 1) % 4;
        else for (int s = 0; s < c; s++) {
            int nx = x + dx[d], ny = y + dy[d]; bool b = false;
            for (auto& o : obs) if (o[0] == nx && o[1] == ny) b = true;
            if (b) break;
            x = nx; y = ny; best = max(best, x * x + y * y);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<int> c1 = {4,-1,3}, c2 = {4,-1,4,-2,4}, c3 = {6,-1,-1,6};
    vector<vector<int>> o1 = {}, o2 = {{2,4}}, o3 = {{0,0}};
    if (Solution().robotSim(c1, o1) != 25) { ok = false; cout << "FAIL 874 ex1\n"; }
    if (Solution().robotSim(c2, o2) != 65) { ok = false; cout << "FAIL 874 ex2\n"; }
    if (Solution().robotSim(c3, o3) != 36) { ok = false; cout << "FAIL 874 ex3\n"; }
    mt19937 rng(10);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1; vector<int> c(n); for (auto& v : c) { int r = rng() % 11; v = r < 9 ? r + 1 : (r == 9 ? -1 : -2); }
        int m = rng() % 10; vector<vector<int>> o(m); for (auto& v : o) v = {int(rng() % 11) - 5, int(rng() % 11) - 5};
        if (Solution().robotSim(c, o) != brute(c, o)) { ok = false; cout << "FAIL 874 brute\n"; break; }
    }
    if (ok) cout << "OK 874\n";
}
