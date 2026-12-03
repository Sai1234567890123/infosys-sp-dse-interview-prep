// LC 2543 Check if Point Is Reachable
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isReachable(int targetX, int targetY) {
        // subtracting keeps the gcd, doubling can only multiply it by 2,
        // so reachable <=> gcd(targetX, targetY) is a power of two
        int g = __gcd(targetX, targetY);
        return (g & (g - 1)) == 0;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().isReachable(6, 9) == false;
    ok &= Solution().isReachable(4, 7) == true;
    // brute: BFS from (1,1) with coordinates capped at C (intermediate points up to 4*target are enough here)
    const int C = 160, T = 40;
    vector<vector<char>> vis(C + 1, vector<char>(C + 1, 0));
    queue<pair<int,int>> q; q.push({1, 1}); vis[1][1] = 1;
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        pair<int,int> nx[4] = {{x, y - x}, {x - y, y}, {2 * x, y}, {x, 2 * y}};
        for (auto [a, b] : nx) if (a >= 1 && b >= 1 && a <= C && b <= C && !vis[a][b]) { vis[a][b] = 1; q.push({a, b}); }
    }
    for (int x = 1; x <= T && ok; x++) for (int y = 1; y <= T; y++)
        if (Solution().isReachable(x, y) != (bool)vis[x][y]) { ok = false; cout << "mismatch " << x << " " << y << "\n"; break; }
    cout << (ok ? "OK 2543" : "FAIL 2543") << "\n";
}
