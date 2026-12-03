// LC 1828 Queries on Number of Points Inside a Circle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countPoints(vector<vector<int>>& points, vector<vector<int>>& queries) {
        vector<int> ans;
        for (auto& q : queries) {
            int cx = q[0], cy = q[1], r2 = q[2] * q[2], cnt = 0;
            for (auto& p : points) {
                int dx = p[0] - cx, dy = p[1] - cy;
                if (dx * dx + dy * dy <= r2) cnt++;    // compare squared distances: no sqrt, no rounding
            }
            ans.push_back(cnt);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,3},{3,3},{5,3},{2,2}}, q{{2,3,1},{4,3,1},{1,1,2}}; ok &= Solution().countPoints(p, q) == vector<int>({3,2,2}); }
    { vector<vector<int>> p{{1,1},{2,2},{3,3},{4,4},{5,5}}, q{{1,2,2},{2,2,2},{4,3,2},{4,3,3}}; ok &= Solution().countPoints(p, q) == vector<int>({2,3,2,4}); }
    cout << (ok ? "OK 1828" : "FAIL 1828") << "\n";
}
