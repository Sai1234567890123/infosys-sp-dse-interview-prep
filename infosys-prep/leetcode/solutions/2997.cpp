// LC 2997 Minimum Number of Operations to Make Array XOR Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        int x = 0;
        for (int v : nums) x ^= v;          // current XOR of the array
        // one bit flip in any element flips exactly that bit of the total XOR,
        // so we need one flip per bit where x and k differ
        return __builtin_popcount(x ^ k);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,1,3,4}; ok &= Solution().minOperations(a,1) == 2; }
    { vector<int> a{2,0,2,0}; ok &= Solution().minOperations(a,0) == 0; }
    puts(ok ? "OK 2997" : "FAIL 2997");
}
