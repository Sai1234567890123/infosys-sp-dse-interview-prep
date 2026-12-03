// LC 2615 Sum of Distances
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> distance(vector<int>& nums) {
        unordered_map<int, vector<int>> groups;            // value -> its indices (increasing)
        for (int i = 0; i < (int)nums.size(); i++) groups[nums[i]].push_back(i);
        vector<long long> ans(nums.size(), 0);
        for (auto& [v, idx] : groups) {
            long long total = 0;
            for (int i : idx) total += i;
            long long leftSum = 0;
            int m = idx.size();
            for (int t = 0; t < m; t++) {
                long long i = idx[t];
                long long rightSum = total - leftSum - i;
                // t indices to the left are all smaller, m-1-t to the right are larger
                ans[i] = (i * t - leftSum) + (rightSum - i * (m - 1 - t));
                leftSum += i;
            }
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,1,1,2}; ok &= Solution().distance(a) == vector<long long>{5,0,3,4,0}; }
    { vector<int> a{0,5,3}; ok &= Solution().distance(a) == vector<long long>{0,0,0}; }
    mt19937 rng(31);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = rng() % 3;
        vector<long long> e(n, 0); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (a[i] == a[j]) e[i] += abs(i - j); ok &= Solution().distance(a) == e; }
    puts(ok ? "OK 2615" : "FAIL 2615");
}
