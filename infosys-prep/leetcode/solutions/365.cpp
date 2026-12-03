// LC 365 Water and Jug Problem
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canMeasureWater(int x, int y, int target) {
        // every reachable total is a combination a*x + b*y (Bezout), so it is a multiple of gcd(x, y),
        // and both jugs together hold at most x + y
        if (target > x + y) return false;
        return target % __gcd(x, y) == 0;
    }
};
// ---- tests ----
bool brute(int x, int y, int t) {   // BFS over (water in jug1, water in jug2)
    vector<vector<bool>> seen(x + 1, vector<bool>(y + 1, false));
    queue<pair<int,int>> q; q.push({0, 0}); seen[0][0] = true;
    while (!q.empty()) {
        auto [a, b] = q.front(); q.pop();
        if (a + b == t) return true;
        int p1 = min(a, y - b), p2 = min(b, x - a);
        vector<pair<int,int>> nx{{x, b}, {a, y}, {0, b}, {a, 0}, {a - p1, b + p1}, {a + p2, b - p2}};
        for (auto [c, d] : nx) if (!seen[c][d]) { seen[c][d] = true; q.push({c, d}); }
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().canMeasureWater(3, 5, 4) == true;
    ok &= Solution().canMeasureWater(2, 6, 5) == false;
    ok &= Solution().canMeasureWater(1, 2, 3) == true;
    mt19937 rng(365);
    for (int it = 0; it < 500 && ok; it++) {
        int x = 1 + rng() % 30, y = 1 + rng() % 30, t = 1 + rng() % 70;
        if (Solution().canMeasureWater(x, y, t) != brute(x, y, t)) { ok = false; cout << "FAIL 365 brute\n"; }
    }
    cout << (ok ? "OK 365" : "FAIL 365") << "\n";
}
