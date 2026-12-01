// LC 1599 Maximum Profit of Operating a Centennial Wheel
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperationsMaxProfit(vector<int>& customers, int boardingCost, int runningCost) {
        int n = customers.size(), waiting = 0, rotations = 0, bestRot = -1;
        long long profit = 0, best = 0;                 // only strictly positive profit counts
        for (int i = 0; i < n || waiting > 0; i++) {
            if (i < n) waiting += customers[i];         // new arrivals before rotation i
            int board = min(4, waiting);
            waiting -= board;
            rotations++;
            profit += (long long)board * boardingCost - runningCost;
            if (profit > best) { best = profit; bestRot = rotations; }   // strict: keep the earliest
        }
        return bestRot;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> c{8,3}; ok &= Solution().minOperationsMaxProfit(c, 5, 6) == 3; }
    { vector<int> c{10,9,6}; ok &= Solution().minOperationsMaxProfit(c, 6, 4) == 7; }
    { vector<int> c{3,4,0,5,1}; ok &= Solution().minOperationsMaxProfit(c, 1, 92) == -1; }
    cout << (ok ? "OK 1599" : "FAIL 1599") << "\n";
}
