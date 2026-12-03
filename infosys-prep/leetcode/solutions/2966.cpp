// LC 2966 Divide Array Into Arrays With Max Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> divideArray(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        // consecutive triples of the sorted array are the tightest possible groups
        for (int i = 0; i < (int)nums.size(); i += 3) {
            if (nums[i + 2] - nums[i] > k) return {};    // even the best grouping fails
            res.push_back({nums[i], nums[i + 1], nums[i + 2]});
        }
        return res;
    }
};
// ---- tests ----
bool possible(multiset<int> s, int k) {   // brute: smallest must go with some two others
    if (s.empty()) return true;
    int a = *s.begin(); s.erase(s.begin());
    vector<int> v(s.begin(), s.end());
    for (size_t i = 0; i < v.size(); i++) for (size_t j = i + 1; j < v.size(); j++) {
        if (max(v[i], v[j]) - a > k) continue;
        multiset<int> t = s; t.erase(t.find(v[i])); t.erase(t.find(v[j]));
        if (possible(t, k)) return true;
    }
    return false;
}
bool valid(vector<int> nums, int k, vector<vector<int>> r) {
    if (r.empty()) return !possible(multiset<int>(nums.begin(), nums.end()), k);
    vector<int> all;
    for (auto& g : r) { if (g.size() != 3) return false; if (*max_element(g.begin(), g.end()) - *min_element(g.begin(), g.end()) > k) return false; all.insert(all.end(), g.begin(), g.end()); }
    sort(all.begin(), all.end()); sort(nums.begin(), nums.end()); return all == nums;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,4,8,7,9,3,5,1}; ok &= valid(a, 2, Solution().divideArray(a, 2)); }
    { vector<int> a{2,4,2,2,5,2}; ok &= Solution().divideArray(a, 2).empty(); }
    { vector<int> a{4,2,9,8,2,12,7,12,10,5,8,5,5,7,9,2,5,11}; ok &= valid(a, 14, Solution().divideArray(a, 14)); }
    mt19937 rng(73);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 3 * (1 + rng() % 3); vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        int k = 1 + rng() % 4; vector<int> c = a;
        if (!valid(a, k, Solution().divideArray(c, k))) ok = false;
    }
    cout << (ok ? "OK 2966" : "FAIL 2966") << "\n";
}
