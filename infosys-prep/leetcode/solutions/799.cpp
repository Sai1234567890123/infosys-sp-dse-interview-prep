// LC 799 Champagne Tower
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double champagneTower(int poured, int query_row, int query_glass) {
        // flow[j] = total champagne that reaches glass j of the current row (may exceed 1)
        vector<double> flow(1, poured);
        for (int r = 0; r < query_row; r++) {
            vector<double> next(r + 2, 0.0);
            for (int j = 0; j <= r; j++) {
                double extra = max(0.0, flow[j] - 1.0);   // the glass keeps 1, the rest overflows
                next[j] += extra / 2;
                next[j + 1] += extra / 2;
            }
            flow = next;
        }
        return min(1.0, flow[query_glass]);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int p, int r, int g, double exp) { double v = Solution().champagneTower(p, r, g); if (fabs(v - exp) > 1e-5) { ok = false; printf("FAIL 799 got %.5f exp %.5f\n", v, exp); } };
    chk(1, 1, 1, 0.0); chk(2, 1, 1, 0.5); chk(100000009, 33, 17, 1.0);
    chk(4, 2, 1, 0.5); chk(4, 2, 0, 0.25); chk(3, 1, 0, 1.0); chk(0, 0, 0, 0.0);
    if (ok) puts("OK 799");
}
