// LC 90 Subsets II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());   // equal values become adjacent
        vector<vector<int>> res;
        vector<int> cur;
        function<void(int)> go = [&](int start) {
            res.push_back(cur);           // every node of the recursion is a subset
            for (int i = start; i < (int)nums.size(); i++) {
                if (i > start && nums[i] == nums[i - 1]) continue;   // same value at same depth -> duplicate
                cur.push_back(nums[i]);
                go(i + 1);
                cur.pop_back();
            }
        };
        go(0);
        return res;
    }
};
// ---- tests ----
bool same(vector<vector<int>> a, vector<vector<int>> b) {
    for (auto& v : a) sort(v.begin(), v.end());
    for (auto& v : b) sort(v.begin(), v.end());
    sort(a.begin(), a.end()); sort(b.begin(), b.end());
    return a == b;
}
vector<vector<int>> brute(vector<int> a) {
    sort(a.begin(), a.end()); set<vector<int>> s; int n = a.size();
    for (int m = 0; m < (1 << n); m++) { vector<int> v; for (int i = 0; i < n; i++) if (m >> i & 1) v.push_back(a[i]); s.insert(v); }
    return vector<vector<int>>(s.begin(), s.end());
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,2}; if (!same(Solution().subsetsWithDup(a), {{},{1},{1,2},{1,2,2},{2},{2,2}})) { ok = false; cout << "FAIL 90 ex1\n"; } }
    { vector<int> a{0}; if (!same(Solution().subsetsWithDup(a), {{},{0}})) { ok = false; cout << "FAIL 90 ex2\n"; } }
    mt19937 rng(8);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 4;
        vector<int> b = a; auto r = Solution().subsetsWithDup(b);
        if (r.size() != brute(a).size() || !same(r, brute(a))) { ok = false; cout << "FAIL 90 brute\n"; break; }
    }
    if (ok) cout << "OK 90\n";
}
