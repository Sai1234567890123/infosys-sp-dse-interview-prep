// LC 2610 Convert an Array Into a 2D Array With Conditions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> findMatrix(vector<int>& nums) {
        vector<int> freq(nums.size() + 1, 0);
        vector<vector<int>> res;
        for (int x : nums) {
            int row = freq[x]++;                  // the k-th copy of x goes to row k
            if (row == (int)res.size()) res.push_back({});
            res[row].push_back(x);
        }
        return res;                               // rows = max frequency, the minimum possible
    }
};
// ---- tests ----
bool valid(const vector<int>& nums, const vector<vector<int>>& g) {
    map<int,int> f; int mx = 0; for (int x : nums) mx = max(mx, ++f[x]);
    if ((int)g.size() != mx) return false;
    map<int,int> h;
    for (auto& r : g) { set<int> s(r.begin(), r.end()); if (s.size() != r.size() || r.empty()) return false; for (int x : r) h[x]++; }
    return h == f;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,3,4,1,2,3,1}, b = {1,2,3,4};
    ok &= valid(a, sol.findMatrix(a)) && sol.findMatrix(a).size() == 3;
    ok &= valid(b, sol.findMatrix(b)) && sol.findMatrix(b).size() == 1;
    mt19937 rng(73);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> v(n); for (int& x : v) x = rng() % n + 1;
        if (!valid(v, sol.findMatrix(v))) ok = false;
    }
    puts(ok ? "OK 2610" : "FAIL 2610");
}
