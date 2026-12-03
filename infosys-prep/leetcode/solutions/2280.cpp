// LC 2280 Minimum Lines to Represent a Line Chart
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumLines(vector<vector<int>>& stockPrices) {
        sort(stockPrices.begin(), stockPrices.end());     // order by day
        int n = stockPrices.size();
        if (n == 1) return 0;
        int lines = 1;
        for (int i = 2; i < n; i++) {
            long long dx1 = stockPrices[i - 1][0] - stockPrices[i - 2][0], dy1 = stockPrices[i - 1][1] - stockPrices[i - 2][1];
            long long dx2 = stockPrices[i][0] - stockPrices[i - 1][0],     dy2 = stockPrices[i][1] - stockPrices[i - 1][1];
            // slopes equal  <=>  dy1/dx1 == dy2/dx2  <=>  dy1*dx2 == dy2*dx1 (exact, no floating point)
            if (dy1 * dx2 != dy2 * dx1) lines++;
        }
        return lines;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p) {   // compare slopes as reduced fractions
    sort(p.begin(), p.end()); int n = p.size(); if (n == 1) return 0;
    auto slope = [&](int i) { long long dx = p[i + 1][0] - p[i][0], dy = p[i + 1][1] - p[i][1]; long long g = __gcd(llabs(dx), llabs(dy)); return make_pair(dy / g, dx / g); };
    int c = 1; for (int i = 1; i + 1 < n; i++) if (slope(i) != slope(i - 1)) c++;
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> p, int exp) { int r = Solution().minimumLines(p); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{1,7},{2,6},{3,5},{4,4},{5,4},{6,3},{7,2},{8,1}}, 3);
    chk({{3,4},{1,2},{7,8},{2,3}}, 1);
    chk({{1,1},{500000000,499999999},{1000000000,999999998}}, 2);   // slopes very close: floating point would fail
    chk({{1,1},{1000000000,1000000000},{2,2}}, 1);
    mt19937 rng(89);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; set<int> days; while ((int)days.size() < n) days.insert(1 + rng() % 12);
        vector<vector<int>> p; for (int d : days) p.push_back({d, (int)(1 + rng() % 4) * d % 7 + 1}); shuffle(p.begin(), p.end(), rng);
        chk(p, brute(p));
    }
    cout << (ok ? "OK 2280" : "FAIL 2280") << "\n";
}
