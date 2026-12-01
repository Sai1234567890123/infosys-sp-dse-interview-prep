// LC 18 4Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> res;
        for (int i = 0; i < n; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;            // skip duplicate firsts
            for (int j = i + 1; j < n; j++) {
                if (j > i + 1 && nums[j] == nums[j - 1]) continue;    // skip duplicate seconds
                int l = j + 1, r = n - 1;
                while (l < r) {
                    long long s = (long long)nums[i] + nums[j] + nums[l] + nums[r]; // can overflow int
                    if (s < target) l++;
                    else if (s > target) r--;
                    else {
                        res.push_back({nums[i], nums[j], nums[l], nums[r]});
                        while (l < r && nums[l] == nums[l + 1]) l++;
                        while (l < r && nums[r] == nums[r - 1]) r--;
                        l++; r--;
                    }
                }
            }
        }
        return res;
    }
};
// ---- tests ----
set<vector<int>> norm(vector<vector<int>> v) { for (auto& t : v) sort(t.begin(), t.end()); return set<vector<int>>(v.begin(), v.end()); }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,0,-1,0,-2,2},{2,2,2,2,2}}; vector<int> tg = {0,8};
    vector<vector<vector<int>>> out = {{{-2,-1,1,2},{-2,0,0,2},{-1,0,0,1}},{{2,2,2,2}}};
    for (int i = 0; i < 2; i++) { auto r = Solution().fourSum(in[i], tg[i]); if (norm(r) != norm(out[i]) || r.size() != out[i].size()) { ok = false; cout << "FAIL 18 ex" << i + 1 << "\n"; } }
    vector<int> big = {1000000000,1000000000,1000000000,1000000000};
    if (!Solution().fourSum(big, -294967296).empty()) { ok = false; cout << "FAIL 18 overflow\n"; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 9 + 1, t = (int)(rng() % 9) - 4; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 9) - 4;
        set<vector<int>> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) for (int l = k + 1; l < n; l++)
            if (a[i] + a[j] + a[k] + a[l] == t) { vector<int> q = {a[i], a[j], a[k], a[l]}; sort(q.begin(), q.end()); e.insert(q); }
        auto r = Solution().fourSum(a, t);
        if (norm(r) != e || r.size() != e.size()) { ok = false; cout << "FAIL 18 brute\n"; }
    }
    if (ok) cout << "OK 18\n";
}
