// LC 985 Sum of Even Numbers After Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> sumEvenAfterQueries(vector<int>& nums, vector<vector<int>>& queries) {
        int even = 0;
        for (int x : nums) if (x % 2 == 0) even += x;   // starting sum of even values
        vector<int> ans;
        for (auto& q : queries) {
            int& x = nums[q[1]];
            if (x % 2 == 0) even -= x;                    // remove old value if it was counted
            x += q[0];
            if (x % 2 == 0) even += x;                    // add new value if it is even
            ans.push_back(even);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4}; vector<vector<int>> q{{1,0},{-3,1},{-4,0},{2,3}}; ok &= Solution().sumEvenAfterQueries(a, q) == vector<int>({8,6,2,4}); }
    { vector<int> a{1}; vector<vector<int>> q{{4,0}}; ok &= Solution().sumEvenAfterQueries(a, q) == vector<int>({0}); }
    cout << (ok ? "OK 985" : "FAIL 985") << "\n";
}
