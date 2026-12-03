// LC 216 Combination Sum III
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    vector<int> cur;
    void go(int start, int k, int left) {
        if ((int)cur.size() == k) { if (left == 0) res.push_back(cur); return; }
        for (int d = start; d <= 9 && d <= left; d++) {   // increasing digits -> no duplicates
            cur.push_back(d);
            go(d + 1, k, left - d);
            cur.pop_back();
        }
    }
public:
    vector<vector<int>> combinationSum3(int k, int n) {
        res.clear(); cur.clear();
        go(1, k, n);
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.combinationSum3(3, 7) == vector<vector<int>>({{1,2,4}});
    ok &= s.combinationSum3(3, 9) == vector<vector<int>>({{1,2,6},{1,3,5},{2,3,4}});
    ok &= s.combinationSum3(4, 1).empty();
    cout << (ok ? "OK 216" : "FAIL 216") << endl;
}
