// LC 46 Permutations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    void go(vector<int>& a, int i) {
        if (i == (int)a.size()) { res.push_back(a); return; }
        for (int j = i; j < (int)a.size(); j++) {
            swap(a[i], a[j]);      // choose a[j] for position i
            go(a, i + 1);
            swap(a[i], a[j]);      // undo
        }
    }
public:
    vector<vector<int>> permute(vector<int>& nums) {
        res.clear();
        go(nums, 0);
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a) {
        Solution s; vector<int> b = a; auto r = s.permute(b);
        sort(r.begin(), r.end()); sort(a.begin(), a.end());
        vector<vector<int>> e; do e.push_back(a); while (next_permutation(a.begin(), a.end()));
        return r == e;
    };
    ok &= chk({1,2,3}); ok &= chk({0,1}); ok &= chk({1}); ok &= chk({-10,3,7,0,5,2});
    cout << (ok ? "OK 46" : "FAIL 46") << endl;
}
