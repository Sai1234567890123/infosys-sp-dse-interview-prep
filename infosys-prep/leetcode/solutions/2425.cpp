// LC 2425 Bitwise XOR of All Pairings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int xorAllNums(vector<int>& nums1, vector<int>& nums2) {
        int ans = 0;
        // each nums1[i] appears in nums2.size() pairs: it survives only if that count is odd
        if (nums2.size() % 2) for (int x : nums1) ans ^= x;
        // likewise each nums2[j] appears nums1.size() times
        if (nums1.size() % 2) for (int x : nums2) ans ^= x;
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,1,3}, b{10,2,5,0}; ok &= Solution().xorAllNums(a,b) == 13; }
    { vector<int> a{1,2}, b{3,4}; ok &= Solution().xorAllNums(a,b) == 0; }
    mt19937 rng(17);
    for (int t = 0; t < 300 && ok; t++) { vector<int> a(1 + rng() % 5), b(1 + rng() % 5); for (auto& x : a) x = rng() % 64; for (auto& x : b) x = rng() % 64;
        int e = 0; for (int x : a) for (int y : b) e ^= x ^ y; ok &= Solution().xorAllNums(a,b) == e; }
    puts(ok ? "OK 2425" : "FAIL 2425");
}
