// LC 40 Combination Sum II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    vector<int> cur;
    void go(vector<int>& c, int start, int left) {
        if (left == 0) { res.push_back(cur); return; }
        for (int i = start; i < (int)c.size() && c[i] <= left; i++) {
            if (i > start && c[i] == c[i - 1]) continue;   // same value at same depth -> duplicate combo
            cur.push_back(c[i]);
            go(c, i + 1, left - c[i]);                     // each element used once
            cur.pop_back();
        }
    }
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        res.clear(); cur.clear();
        go(candidates, 0, target);
        return res;
    }
};
// ---- tests ----
vector<vector<int>> norm(vector<vector<int>> v) { for (auto& x : v) sort(x.begin(), x.end()); sort(v.begin(), v.end()); return v; }
vector<vector<int>> brute(vector<int> c, int t) {
    set<vector<int>> s; int n = c.size();
    for (int m = 0; m < (1 << n); m++) { vector<int> v; int sum = 0; for (int i = 0; i < n; i++) if (m >> i & 1) { v.push_back(c[i]); sum += c[i]; }
        if (sum == t) { sort(v.begin(), v.end()); s.insert(v); } }
    return vector<vector<int>>(s.begin(), s.end());
}
int main() {
    bool ok = true;
    { Solution s; vector<int> c = {10,1,2,7,6,1,5}; ok &= norm(s.combinationSum2(c, 8)) == norm({{1,1,6},{1,2,5},{1,7},{2,6}}); }
    { Solution s; vector<int> c = {2,5,2,1,2}; ok &= norm(s.combinationSum2(c, 5)) == norm({{1,2,2},{5}}); }
    mt19937 rng(9);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 12 + 1; vector<int> c(n); for (auto& x : c) x = rng() % 6 + 1; int t = rng() % 15 + 1;
        Solution s; vector<int> cc = c;
        if (norm(s.combinationSum2(cc, t)) != brute(c, t)) ok = false;
    }
    cout << (ok ? "OK 40" : "FAIL 40") << endl;
}
