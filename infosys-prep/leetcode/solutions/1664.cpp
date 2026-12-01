// LC 1664 Ways to Make a Fair Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int waysToMakeFair(vector<int>& nums) {
        int totEven = 0, totOdd = 0;
        for (int i = 0; i < (int)nums.size(); i++) (i % 2 ? totOdd : totEven) += nums[i];
        int leftEven = 0, leftOdd = 0, cnt = 0;   // sums strictly before i
        for (int i = 0; i < (int)nums.size(); i++) {
            int rightEven = totEven - leftEven - (i % 2 == 0 ? nums[i] : 0);
            int rightOdd  = totOdd  - leftOdd  - (i % 2 == 1 ? nums[i] : 0);
            // removing i shifts everything after it by one, so right-side parities swap
            if (leftEven + rightOdd == leftOdd + rightEven) cnt++;
            (i % 2 ? leftOdd : leftEven) += nums[i];
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int c = 0;
    for (int r = 0; r < (int)a.size(); r++) { int e = 0, o = 0, k = 0; for (int i = 0; i < (int)a.size(); i++) if (i != r) { (k % 2 ? o : e) += a[i]; k++; } c += e == o; }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,6,4}; ok &= Solution().waysToMakeFair(a) == 1; }
    { vector<int> a{1,1,1}; ok &= Solution().waysToMakeFair(a) == 3; }
    { vector<int> a{1,2,3}; ok &= Solution().waysToMakeFair(a) == 0; }
    mt19937 rng(9);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 8; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3; ok &= Solution().waysToMakeFair(a) == brute(a); }
    puts(ok ? "OK 1664" : "FAIL 1664");
}
