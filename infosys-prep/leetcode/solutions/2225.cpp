// LC 2225 Find Players With Zero or One Losses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> findWinners(vector<vector<int>>& matches) {
        map<int, int> losses;                           // player -> number of losses (ordered by id)
        for (auto &m : matches) {
            losses[m[0]];                               // make sure winners appear with 0 losses
            losses[m[1]]++;
        }
        vector<vector<int>> ans(2);
        for (auto &[p, l] : losses) {
            if (l == 0) ans[0].push_back(p);
            else if (l == 1) ans[1].push_back(p);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> m{{1,3},{2,3},{3,6},{5,6},{5,7},{4,5},{4,8},{4,9},{10,4},{10,9}};
      ok &= Solution().findWinners(m) == vector<vector<int>>{{1,2,10},{4,5,7,8}}; }
    { vector<vector<int>> m{{2,3},{1,3},{5,4},{6,4}};
      ok &= Solution().findWinners(m) == vector<vector<int>>{{1,2,5,6},{}}; }
    cout << (ok ? "OK 2225" : "FAIL 2225") << endl;
}
