// LC 31 Next Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size(), i = n - 2;
        while (i >= 0 && nums[i] >= nums[i + 1]) i--;     // rightmost "ascent" position
        if (i >= 0) {
            int j = n - 1;
            while (nums[j] <= nums[i]) j--;                 // rightmost element bigger than nums[i]
            swap(nums[i], nums[j]);
        }
        reverse(nums.begin() + i + 1, nums.end());          // suffix was non-increasing: make it smallest
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    auto chk = [&](vector<int> a, vector<int> e) { s.nextPermutation(a); if (a != e) ok = false; };
    chk({1,2,3}, {1,3,2}); chk({3,2,1}, {1,2,3}); chk({1,1,5}, {1,5,1});
    mt19937 rng(21);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 7 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 4;
        vector<int> e = a; next_permutation(e.begin(), e.end()); s.nextPermutation(a); if (a != e) ok = false;
    }
    puts(ok ? "OK 31" : "FAIL 31");
}
