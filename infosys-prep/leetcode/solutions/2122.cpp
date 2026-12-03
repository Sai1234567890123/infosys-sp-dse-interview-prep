// LC 2122 Recover the Original Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> recoverArray(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int m = nums.size();
        // the smallest number is lower of some element, so its partner nums[i] gives 2k = nums[i] - nums[0]
        for (int i = 1; i < m; i++) {
            int twoK = nums[i] - nums[0];
            if (twoK <= 0 || twoK % 2) continue;     // k must be a positive integer
            vector<bool> used(m, false);
            vector<int> arr;
            int hi = 0;                              // pointer searching for the higher partner
            for (int lo = 0; lo < m; lo++) {
                if (used[lo]) continue;              // already taken as someone's higher value
                hi = max(hi, lo + 1);
                while (hi < m && (used[hi] || nums[hi] - nums[lo] < twoK)) hi++;
                if (hi == m || nums[hi] - nums[lo] != twoK) break;   // smallest unused must be a lower value
                used[lo] = used[hi] = true;
                arr.push_back(nums[lo] + twoK / 2);
            }
            if ((int)arr.size() * 2 == m) return arr;
        }
        return {};
    }
};
// ---- tests ----
bool valid(vector<int> nums, const vector<int>& arr) {
    if (arr.size() * 2 != nums.size()) return false;
    int k = *min_element(arr.begin(), arr.end()) - *min_element(nums.begin(), nums.end());
    if (k <= 0) return false;
    vector<int> built; for (int a : arr) { built.push_back(a - k); built.push_back(a + k); }
    sort(built.begin(), built.end()); sort(nums.begin(), nums.end());
    return built == nums;
}
int main() {
    bool ok = true;
    { vector<int> a{2,10,6,4,8,12}, c = a; ok &= valid(c, Solution().recoverArray(a)); }
    { vector<int> a{1,1,3,3}, c = a; ok &= valid(c, Solution().recoverArray(a)); }
    { vector<int> a{5,435}, c = a; ok &= valid(c, Solution().recoverArray(a)); }
    if (!ok) { cout << "FAIL 2122 examples\n"; return 0; }
    mt19937 rng(47);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 7, k = 1 + rng() % 4; vector<int> nums;
        for (int i = 0; i < n; i++) { int a = k + 1 + rng() % 10; nums.push_back(a - k); nums.push_back(a + k); }
        shuffle(nums.begin(), nums.end(), rng);
        auto c = nums;
        if (!valid(c, Solution().recoverArray(nums))) { cout << "FAIL 2122 brute\n"; return 0; }
    }
    cout << "OK 2122\n";
}
