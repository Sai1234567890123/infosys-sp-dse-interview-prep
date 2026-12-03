// LC 15 3Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> res;
        for (int i = 0; i < n - 2; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;   // same first value -> same triples
            if (nums[i] > 0) break;                           // three positives cannot sum to 0
            int l = i + 1, r = n - 1;
            while (l < r) {
                int s = nums[i] + nums[l] + nums[r];
                if (s < 0) l++;
                else if (s > 0) r--;
                else {
                    res.push_back({nums[i], nums[l], nums[r]});
                    while (l < r && nums[l] == nums[l + 1]) l++; // skip duplicate seconds
                    while (l < r && nums[r] == nums[r - 1]) r--; // skip duplicate thirds
                    l++; r--;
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
    vector<vector<int>> in = {{-1,0,1,2,-1,-4},{0,1,1},{0,0,0}}; vector<vector<vector<int>>> out = {{{-1,-1,2},{-1,0,1}},{},{{0,0,0}}};
    for (int i = 0; i < 3; i++) { auto r = Solution().threeSum(in[i]); if (norm(r) != norm(out[i]) || r.size() != out[i].size()) { ok = false; cout << "FAIL 15 ex" << i + 1 << "\n"; } }
    mt19937 rng(22);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 3; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 11) - 5;
        set<vector<int>> e; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) if (a[i] + a[j] + a[k] == 0) { vector<int> t = {a[i], a[j], a[k]}; sort(t.begin(), t.end()); e.insert(t); }
        auto r = Solution().threeSum(a);
        if (norm(r) != e || r.size() != e.size()) { ok = false; cout << "FAIL 15 brute\n"; }
    }
    if (ok) cout << "OK 15\n";
}
