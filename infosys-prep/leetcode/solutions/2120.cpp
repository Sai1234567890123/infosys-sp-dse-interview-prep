// LC 2120 Execution of All Suffix Instructions Staying in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> executeInstructions(int n, vector<int>& startPos, string s) {
        int m = s.size();
        vector<int> ans(m);
        for (int i = 0; i < m; i++) {               // simulate each suffix (m <= 500, so O(m^2) is fine)
            int r = startPos[0], c = startPos[1], cnt = 0;
            for (int j = i; j < m; j++) {
                if (s[j] == 'L') c--; else if (s[j] == 'R') c++;
                else if (s[j] == 'U') r--; else r++;
                if (r < 0 || r >= n || c < 0 || c >= n) break;   // this move would leave the grid
                cnt++;
            }
            ans[i] = cnt;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> p{0,1}; ok &= Solution().executeInstructions(3, p, "RRDDLU") == vector<int>({1,5,4,3,1,0}); }
    { vector<int> p{1,1}; ok &= Solution().executeInstructions(2, p, "LURD") == vector<int>({4,1,0,0}); }
    { vector<int> p{0,0}; ok &= Solution().executeInstructions(1, p, "LRUD") == vector<int>({0,0,0,0}); }
    cout << (ok ? "OK 2120" : "FAIL 2120") << "\n";
}
