// LC 2295 Replace Elements in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;               // value -> index in nums
        for (int i = 0; i < (int)nums.size(); i++) pos[nums[i]] = i;
        for (auto& op : operations) {
            int i = pos[op[0]];                    // where the old value sits
            pos.erase(op[0]);
            nums[i] = op[1];
            pos[op[1]] = i;                        // new value takes that slot
        }
        return nums;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2,4,6}; vector<vector<int>> o{{1,3},{4,7},{6,1}}; ok &= Solution().arrayChange(a,o) == vector<int>{3,2,7,1}; }
    { vector<int> a{1,2}; vector<vector<int>> o{{1,3},{2,1},{3,2}}; ok &= Solution().arrayChange(a,o) == vector<int>{2,1}; }
    puts(ok ? "OK 2295" : "FAIL 2295");
}
