// LC 2343 Query Kth Smallest Trimmed Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> smallestTrimmedNumbers(vector<string>& nums, vector<vector<int>>& queries) {
        int n = nums.size(), L = nums[0].size();
        vector<int> ans;
        for (auto &q : queries) {
            int k = q[0], t = q[1];
            vector<int> idx(n);
            iota(idx.begin(), idx.end(), 0);
            // equal-length digit strings compare like numbers; ties broken by index
            sort(idx.begin(), idx.end(), [&](int a, int b) {
                int c = nums[a].compare(L - t, t, nums[b], L - t, t);
                return c != 0 ? c < 0 : a < b;
            });
            ans.push_back(idx[k - 1]);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> n{"102","473","251","814"}; vector<vector<int>> q{{1,1},{2,3},{4,2},{1,2}};
      ok &= Solution().smallestTrimmedNumbers(n, q) == vector<int>{2,2,1,0}; }
    { vector<string> n{"24","37","96","04"}; vector<vector<int>> q{{2,1},{2,2}};
      ok &= Solution().smallestTrimmedNumbers(n, q) == vector<int>{3,0}; }
    cout << (ok ? "OK 2343" : "FAIL 2343") << endl;
}
