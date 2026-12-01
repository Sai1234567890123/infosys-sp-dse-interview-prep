// LC 1620 Coordinate With Maximum Network Quality
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> bestCoordinate(vector<vector<int>>& towers, int radius) {
        int bestQ = 0; vector<int> best{0, 0};
        // the best point lies within the towers' bounding box 0..50
        for (int x = 0; x <= 50; x++) for (int y = 0; y <= 50; y++) {
            int q = 0;
            for (auto& t : towers) {
                int d2 = (t[0] - x) * (t[0] - x) + (t[1] - y) * (t[1] - y);
                if (d2 <= radius * radius) q += (int)floor(t[2] / (1 + sqrt((double)d2)));   // compare squared: no float error
            }
            if (q > bestQ) { bestQ = q; best = {x, y}; }   // strict '>' keeps the lexicographically smallest
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> t{{1,2,5},{2,1,7},{3,1,9}}; ok &= Solution().bestCoordinate(t, 2) == vector<int>({2,1}); }
    { vector<vector<int>> t{{23,11,21}}; ok &= Solution().bestCoordinate(t, 9) == vector<int>({23,11}); }
    { vector<vector<int>> t{{1,2,13},{2,1,7},{0,1,9}}; ok &= Solution().bestCoordinate(t, 2) == vector<int>({1,2}); }
    cout << (ok ? "OK 1620" : "FAIL 1620") << "\n";
}
