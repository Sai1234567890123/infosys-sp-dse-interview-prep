// LC 398 Random Pick Index
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    Solution(vector<int>& nums) : rng(12345) {
        for (int i = 0; i < (int)nums.size(); i++) where[nums[i]].push_back(i);   // value -> all its indices
    }
    
    int pick(int target) {
        vector<int>& v = where[target];
        return v[rng() % v.size()];   // each index of target equally likely
    }
private:
    unordered_map<int, vector<int>> where;
    mt19937 rng;
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<int> nums = {1,2,3,3,3};
    Solution s(nums);
    if (s.pick(1) != 0) { ok = false; puts("FAIL 398 pick(1)"); }
    map<int,int> freq;
    for (int t = 0; t < 30000; t++) { int r = s.pick(3); if (r < 2 || r > 4) { ok = false; puts("FAIL 398 invalid"); break; } freq[r]++; }
    for (int i = 2; i <= 4; i++) if (freq[i] < 9000 || freq[i] > 11000) { ok = false; printf("FAIL 398 not uniform idx %d: %d\n", i, freq[i]); }
    if (ok) puts("OK 398");
}
