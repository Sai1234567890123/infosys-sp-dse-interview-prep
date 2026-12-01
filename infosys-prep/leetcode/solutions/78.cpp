// LC 78 Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> cur;
        // at each index decide: skip it or take it
        function<void(int)> go = [&](int i) {
            if (i == (int)nums.size()) { res.push_back(cur); return; }
            go(i + 1);                 // skip nums[i]
            cur.push_back(nums[i]);
            go(i + 1);                 // take nums[i]
            cur.pop_back();
        };
        go(0);
        return res;
    }
};
// ---- tests ----
bool same(vector<vector<int>> a, vector<vector<int>> b) {   // any order accepted
    for (auto& v : a) sort(v.begin(), v.end());
    for (auto& v : b) sort(v.begin(), v.end());
    sort(a.begin(), a.end()); sort(b.begin(), b.end());
    return a == b;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; if (!same(Solution().subsets(a), {{},{1},{2},{1,2},{3},{1,3},{2,3},{1,2,3}})) { ok = false; cout << "FAIL 78 ex1\n"; } }
    { vector<int> a{0}; if (!same(Solution().subsets(a), {{},{0}})) { ok = false; cout << "FAIL 78 ex2\n"; } }
    if (ok) cout << "OK 78\n";
}
