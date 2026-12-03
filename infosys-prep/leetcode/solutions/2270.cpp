// LC 2270 Number of Ways to Split Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int waysToSplitArray(vector<int>& nums) {
        long long total = 0, left = 0;
        for (int x : nums) total += x;
        int cnt = 0;
        for (size_t i = 0; i + 1 < nums.size(); i++) {   // right part must be non-empty
            left += nums[i];
            if (left >= total - left) cnt++;
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {10,4,-8,7}, b = {2,3,1,0};
    ok &= sol.waysToSplitArray(a) == 2;
    ok &= sol.waysToSplitArray(b) == 2;
    puts(ok ? "OK 2270" : "FAIL 2270");
}
