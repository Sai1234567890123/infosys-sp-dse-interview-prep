// LC 1499 Max Value of Equation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaxValueOfEquation(vector<vector<int>>& points, int k) {
        // For i < j: yi + yj + xj - xi = (yi - xi) + (yj + xj).
        // So for each j we need the max (yi - xi) among earlier points with xj - xi <= k.
        deque<int> dq;                    // indices, with (y - x) decreasing from front to back
        int best = INT_MIN;
        for (int j = 0; j < (int)points.size(); j++) {
            int xj = points[j][0], yj = points[j][1];
            while (!dq.empty() && xj - points[dq.front()][0] > k) dq.pop_front();   // too far left
            if (!dq.empty()) {
                int i = dq.front();
                best = max(best, points[i][1] - points[i][0] + yj + xj);
            }
            // j dominates any earlier point with smaller or equal (y - x): it is also closer
            while (!dq.empty() && points[dq.back()][1] - points[dq.back()][0] <= yj - xj) dq.pop_back();
            dq.push_back(j);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> p = {{1,3},{2,0},{5,10},{6,-10}}; if (Solution().findMaxValueOfEquation(p, 1) != 4) { ok = false; cout << "FAIL 1499 ex1\n"; } }
    { vector<vector<int>> p = {{0,0},{3,0},{9,2}}; if (Solution().findMaxValueOfEquation(p, 3) != 3) { ok = false; cout << "FAIL 1499 ex2\n"; } }
    mt19937 rng(14);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 2; set<int> xs; while ((int)xs.size() < n) xs.insert((int)(rng() % 30) - 15);
        vector<vector<int>> p; for (int x : xs) p.push_back({x, (int)(rng() % 41) - 20});
        int k = rng() % 12, exp = INT_MIN; bool any = false;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (p[j][0] - p[i][0] <= k) { any = true; exp = max(exp, p[i][1] + p[j][1] + p[j][0] - p[i][0]); }
        if (!any) continue;               // the problem guarantees a valid pair
        if (Solution().findMaxValueOfEquation(p, k) != exp) { ok = false; cout << "FAIL 1499 brute\n"; }
    }
    if (ok) cout << "OK 1499\n";
}
