// LC 2640 Find the Score of All Prefixes of an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> findPrefixScore(vector<int>& nums) {
        vector<long long> ans;
        long long mx = 0, score = 0;
        for (int x : nums) {
            mx = max(mx, (long long)x);   // max of the prefix so far
            score += x + mx;              // conver[i] = nums[i] + prefix max
            ans.push_back(score);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,3,7,5,10}, b = {1,1,2,4,8,16};
    ok &= sol.findPrefixScore(a) == vector<long long>({4,10,24,36,56});
    ok &= sol.findPrefixScore(b) == vector<long long>({2,4,8,16,32,64});
    puts(ok ? "OK 2640" : "FAIL 2640");
}
