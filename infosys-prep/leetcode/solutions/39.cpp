// LC 39 Combination Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    vector<int> cur;
    void go(vector<int>& c, int i, int left) {
        if (left == 0) { res.push_back(cur); return; }
        if (i == (int)c.size() || c[i] > left) return;   // sorted: nothing further fits
        cur.push_back(c[i]); go(c, i, left - c[i]); cur.pop_back();  // use c[i] again (stay at i)
        go(c, i + 1, left);                                          // move on to bigger numbers
    }
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        res.clear(); cur.clear();
        go(candidates, 0, target);
        return res;
    }
};
// ---- tests ----
vector<vector<int>> norm(vector<vector<int>> v) { for (auto& x : v) sort(x.begin(), x.end()); sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { Solution s; vector<int> c = {2,3,6,7}; ok &= norm(s.combinationSum(c, 7)) == norm({{2,2,3},{7}}); }
    { Solution s; vector<int> c = {2,3,5}; ok &= norm(s.combinationSum(c, 8)) == norm({{2,2,2,2},{2,3,3},{3,5}}); }
    { Solution s; vector<int> c = {2}; ok &= s.combinationSum(c, 1).empty(); }
    cout << (ok ? "OK 39" : "FAIL 39") << endl;
}
