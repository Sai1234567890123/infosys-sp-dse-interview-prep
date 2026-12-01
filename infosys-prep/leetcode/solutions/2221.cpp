// LC 2221 Find Triangular Sum of an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int triangularSum(vector<int>& nums) {
        // Simulate in place: after each round the array is one shorter.
        for (int len = nums.size(); len > 1; len--)
            for (int i = 0; i + 1 < len; i++)
                nums[i] = (nums[i] + nums[i + 1]) % 10;
        return nums[0];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().triangularSum(a) != e) ok = false, cout << "FAIL 2221 ex\n"; };
    chk({1,2,3,4,5}, 8); chk({5}, 5);
    if (ok) cout << "OK 2221\n";
}
