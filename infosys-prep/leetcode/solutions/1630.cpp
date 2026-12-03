// LC 1630 Arithmetic Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> checkArithmeticSubarrays(vector<int>& nums, vector<int>& l, vector<int>& r) {
        vector<bool> ans;
        for (size_t q = 0; q < l.size(); q++) {
            vector<int> a(nums.begin() + l[q], nums.begin() + r[q] + 1);
            sort(a.begin(), a.end());                   // an arithmetic rearrangement must be the sorted order
            bool good = true;
            for (size_t i = 2; i < a.size() && good; i++)
                if (a[i] - a[i - 1] != a[1] - a[0]) good = false;
            ans.push_back(good);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> n{4,6,5,9,3,7}, l{0,0,2}, r{2,3,5}; ok &= Solution().checkArithmeticSubarrays(n, l, r) == vector<bool>{true,false,true}; }
    { vector<int> n{-12,-9,-3,-12,-6,15,20,-25,-20,-15,-10}, l{0,1,6,4,8,7}, r{4,4,9,7,9,10};
      ok &= Solution().checkArithmeticSubarrays(n, l, r) == vector<bool>{false,true,false,false,true,true}; }
    cout << (ok ? "OK 1630" : "FAIL 1630") << endl;
}
