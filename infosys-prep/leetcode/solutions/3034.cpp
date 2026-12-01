// LC 3034 Number of Subarrays That Match a Pattern I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countMatchingSubarrays(vector<int>& nums, vector<int>& pattern) {
        int n = nums.size(), m = pattern.size(), cnt = 0;
        for (int i = 0; i + m < n; i++) {                 // subarray nums[i..i+m]
            bool good = true;
            for (int k = 0; k < m && good; k++) {
                int a = nums[i + k], b = nums[i + k + 1];
                int sign = (b > a) - (b < a);              // 1 up, 0 equal, -1 down
                if (sign != pattern[k]) good = false;
            }
            cnt += good;
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5,6}, p{1,1}; ok &= Solution().countMatchingSubarrays(a, p) == 4; }
    { vector<int> a{1,4,4,1,3,5,5,3}, p{1,0,-1}; ok &= Solution().countMatchingSubarrays(a, p) == 2; }
    cout << (ok ? "OK 3034" : "FAIL 3034") << "\n";
}
