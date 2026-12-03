// LC 2679 Sum in a Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int matrixSum(vector<vector<int>>& nums) {
        // Sorting each row descending lines up the elements removed in the same round in one column
        for (auto& row : nums) sort(row.rbegin(), row.rend());
        int score = 0, m = nums[0].size();
        for (int c = 0; c < m; c++) {
            int mx = 0;
            for (auto& row : nums) mx = max(mx, row[c]);
            score += mx;                      // the largest of the removed values is added
        }
        return score;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> a = {{7,2,1},{6,4,2},{6,5,3},{3,2,1}}, b = {{1}};
    if (Solution().matrixSum(a) != 15) { ok = false; cout << "FAIL 2679 ex1\n"; }
    if (Solution().matrixSum(b) != 1) { ok = false; cout << "FAIL 2679 ex2\n"; }
    if (ok) cout << "OK 2679\n";
}
