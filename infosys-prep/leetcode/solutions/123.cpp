// LC 123 Best Time to Buy and Sell Stock III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // best cash after each stage of "buy1 -> sell1 -> buy2 -> sell2"
        int buy1 = INT_MIN, sell1 = 0, buy2 = INT_MIN, sell2 = 0;
        for (int p : prices) {
            buy1  = max(buy1, -p);            // first buy
            sell1 = max(sell1, buy1 + p);     // first sell
            buy2  = max(buy2, sell1 - p);     // second buy uses profit of the first
            sell2 = max(sell2, buy2 + p);     // second sell
        }
        return sell2;   // covers 0, 1 or 2 transactions
    }
};
// ---- tests ----
int brute(vector<int>& p) {
    int n = p.size(), best = 0;
    for (int a = 0; a < n; a++) for (int b = a; b < n; b++) {
        best = max(best, p[b] - p[a]);
        for (int c = b; c < n; c++) for (int d = c; d < n; d++) best = max(best, p[b] - p[a] + p[d] - p[c]);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,int>> ex = {{{3,3,5,0,0,3,1,4},6},{{1,2,3,4,5},4},{{7,6,4,3,1},0}};
    for (auto& [v, e] : ex) if (Solution().maxProfit(v) != e) { ok = false; printf("FAIL 123 example\n"); }
    mt19937 rng(27);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%10+1); for (auto& x : v) x = rng()%10;
        if (Solution().maxProfit(v) != brute(v)) { ok = false; printf("FAIL 123 brute\n"); break; }
    }
    if (ok) printf("OK 123\n");
}
