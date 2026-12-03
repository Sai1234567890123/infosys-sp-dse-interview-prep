// LC 2799 Count Complete Subarrays in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countCompleteSubarrays(vector<int>& nums) {
        int total = unordered_set<int>(nums.begin(), nums.end()).size();   // distinct in whole array
        unordered_map<int, int> cnt;
        int n = nums.size(), l = 0, ans = 0;
        for (int r = 0; r < n; r++) {
            cnt[nums[r]]++;
            // shrink while [l+1..r] would still be complete
            while ((int)cnt.size() == total) {
                if (--cnt[nums[l]] == 0) cnt.erase(nums[l]);
                l++;
            }
            ans += l;   // starts 0..l-1 all give complete subarrays ending at r
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a) { int n = a.size(), T = set<int>(a.begin(), a.end()).size(), r = 0;
    for (int i = 0; i < n; i++) { set<int> s; for (int j = i; j < n; j++) { s.insert(a[j]); if ((int)s.size() == T) r++; } } return r; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().countCompleteSubarrays(a); if (r != exp) { ok = false; printf("FAIL 2799 got %d exp %d\n", r, exp); } };
    chk({1,3,1,2,2}, 4); chk({5,5,5,5}, 10);
    mt19937 rng(7);
    for (int t = 0; t < 400; t++) { int n = rng() % 12 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 4 + 1; chk(a, brute(a)); }
    if (ok) puts("OK 2799");
}
