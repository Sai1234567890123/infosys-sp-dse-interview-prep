// LC 2943 Maximize Area of Square Hole in Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    // longest run of consecutive removable bars; removing r bars in a row leaves a gap of r+1
    int longestGap(vector<int> bars) {
        sort(bars.begin(), bars.end());
        int best = 1, run = 1;
        for (size_t i = 1; i < bars.size(); i++) {
            run = (bars[i] == bars[i - 1] + 1) ? run + 1 : 1;
            best = max(best, run);
        }
        return best + 1;
    }
    int maximizeSquareHoleArea(int n, int m, vector<int>& hBars, vector<int>& vBars) {
        int side = min(longestGap(hBars), longestGap(vBars));   // a square is limited by the smaller side
        return side * side;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> h{2,3}, v{2}; ok &= Solution().maximizeSquareHoleArea(2, 1, h, v) == 4; }
    { vector<int> h{2}, v{2}; ok &= Solution().maximizeSquareHoleArea(1, 1, h, v) == 4; }
    { vector<int> h{2,3}, v{2,4}; ok &= Solution().maximizeSquareHoleArea(2, 3, h, v) == 4; }
    cout << (ok ? "OK 2943" : "FAIL 2943") << endl;
}
