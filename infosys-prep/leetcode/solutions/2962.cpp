// LC 2962 Count Subarrays Where Max Element Appears at Least K Times
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int k) {
        int mx = *max_element(nums.begin(), nums.end());
        long long ans = 0;
        int left = 0, cnt = 0;                    // cnt = copies of mx in nums[left..right]
        for (int right = 0; right < (int)nums.size(); right++) {
            if (nums[right] == mx) cnt++;
            while (cnt >= k) {                    // shrink until the window has k-1 copies
                if (nums[left] == mx) cnt--;
                left++;
            }
            ans += left;                          // starts 0..left-1 all give >= k copies ending at right
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    int mx = *max_element(a.begin(), a.end()); long long c = 0;
    for (int i = 0; i < (int)a.size(); i++) { int t = 0; for (int j = i; j < (int)a.size(); j++) { t += a[j] == mx; c += t >= k; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,3,3}; ok &= Solution().countSubarrays(a,2) == 6; }
    { vector<int> a{1,4,2,1}; ok &= Solution().countSubarrays(a,3) == 0; }
    mt19937 rng(16);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 10, k = 1 + rng() % 4; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3; ok &= Solution().countSubarrays(a,k) == brute(a,k); }
    puts(ok ? "OK 2962" : "FAIL 2962");
}
