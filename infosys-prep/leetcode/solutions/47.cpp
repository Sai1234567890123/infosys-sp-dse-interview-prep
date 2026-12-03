// LC 47 Permutations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    vector<int> cur;
    vector<bool> used;
    void backtrack(const vector<int>& nums) {
        if (cur.size() == nums.size()) { res.push_back(cur); return; }
        for (int i = 0; i < (int)nums.size(); i++) {
            if (used[i]) continue;
            // equal values: only use copy i if copy i-1 is already placed, so each value order is built once
            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;
            used[i] = true; cur.push_back(nums[i]);
            backtrack(nums);
            used[i] = false; cur.pop_back();
        }
    }
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());        // duplicates become neighbours
        res.clear(); cur.clear(); used.assign(nums.size(), false);
        backtrack(nums);
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<int> a) {
    sort(a.begin(), a.end()); vector<vector<int>> r;
    do r.push_back(a); while (next_permutation(a.begin(), a.end()));
    return r;
}
vector<vector<int>> sorted(vector<vector<int>> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<int> a{1,1,2}; ok &= sorted(Solution().permuteUnique(a)) == sorted({{1,1,2},{1,2,1},{2,1,1}}); }
    { vector<int> a{1,2,3}; ok &= sorted(Solution().permuteUnique(a)) == sorted({{1,2,3},{1,3,2},{2,1,3},{2,3,1},{3,1,2},{3,2,1}}); }
    if (!ok) cout << "FAIL 47 example\n";
    mt19937 rng(97);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 5) - 2;
        auto c = a;
        auto got = Solution().permuteUnique(c);
        if (sorted(got) != brute(a) || set<vector<int>>(got.begin(), got.end()).size() != got.size()) { ok = false; cout << "FAIL 47 brute\n"; }
    }
    if (ok) cout << "OK 47\n";
}
