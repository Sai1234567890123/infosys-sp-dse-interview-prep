// LC 2249 Count Lattice Points Inside a Circle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countLatticePoints(vector<vector<int>>& circles) {
        // coordinates stay in [0, 200] because r <= min(x, y) and x, y <= 100
        int cnt = 0;
        for (int x = 0; x <= 200; x++)
            for (int y = 0; y <= 200; y++)
                for (auto& c : circles) {
                    int dx = x - c[0], dy = y - c[1];
                    if (dx * dx + dy * dy <= c[2] * c[2]) { cnt++; break; } // inside one circle is enough
                }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> c, int e) { if (Solution().countLatticePoints(c) != e) ok = false, cout << "FAIL 2249 ex\n"; };
    chk({{2,2,1}}, 5); chk({{2,2,2},{3,4,1}}, 16);
    if (ok) cout << "OK 2249\n";
}
