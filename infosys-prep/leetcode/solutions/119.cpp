// LC 119 Pascal's Triangle II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getRow(int rowIndex) {
        vector<int> row(rowIndex + 1, 0);
        row[0] = 1;
        for (int r = 1; r <= rowIndex; r++)
            for (int c = r; c >= 1; c--)       // go right-to-left so row[c-1] is still the old value
                row[c] += row[c - 1];
        return row;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().getRow(3) == vector<int>{1,3,3,1};
    ok &= Solution().getRow(0) == vector<int>{1};
    ok &= Solution().getRow(1) == vector<int>{1,1};
    { auto r = Solution().getRow(33); ok &= r[16] == 1166803110 && r[33] == 1; }   // C(33,16)
    cout << (ok ? "OK 119" : "FAIL 119") << "\n";
}
