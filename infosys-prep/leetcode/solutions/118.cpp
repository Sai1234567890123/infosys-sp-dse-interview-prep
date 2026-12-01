// LC 118 Pascal's Triangle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> t;
        for (int r = 0; r < numRows; r++) {
            vector<int> row(r + 1, 1);                     // edges are 1
            for (int c = 1; c < r; c++)
                row[c] = t[r - 1][c - 1] + t[r - 1][c];    // sum of the two above
            t.push_back(row);
        }
        return t;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().generate(5) == vector<vector<int>>{{1},{1,1},{1,2,1},{1,3,3,1},{1,4,6,4,1}};
    ok &= Solution().generate(1) == vector<vector<int>>{{1}};
    cout << (ok ? "OK 118" : "FAIL 118") << "\n";
}
