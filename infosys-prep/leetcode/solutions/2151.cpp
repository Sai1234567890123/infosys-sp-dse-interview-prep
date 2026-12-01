// LC 2151 Maximum Good People Based on Statements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumGood(vector<vector<int>>& statements) {
        int n = statements.size(), best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {        // mask = guess of who is good
            bool okMask = true;
            for (int i = 0; i < n && okMask; i++) {
                if (!(mask >> i & 1)) continue;               // bad people may say anything
                for (int j = 0; j < n; j++) {
                    int st = statements[i][j];
                    if (st != 2 && st != (mask >> j & 1)) { okMask = false; break; }   // a good person lied
                }
            }
            if (okMask) best = max(best, __builtin_popcount(mask));
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{2,1,2},{1,2,2},{2,0,2}}, b = {{2,0},{0,2}};
    ok &= sol.maximumGood(a) == 2;
    ok &= sol.maximumGood(b) == 1;
    puts(ok ? "OK 2151" : "FAIL 2151");
}
