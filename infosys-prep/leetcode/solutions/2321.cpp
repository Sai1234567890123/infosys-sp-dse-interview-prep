// LC 2321 Maximum Score Of Spliced Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // best total of 'a' after swapping in one subarray of 'b' (or nothing)
    int bestAfterSwap(vector<int>& a, vector<int>& b) {
        int sum = 0, cur = 0, bestGain = 0;   // Kadane on gain[i] = b[i] - a[i]
        for (size_t i = 0; i < a.size(); i++) {
            sum += a[i];
            cur = max(0, cur + b[i] - a[i]);  // drop a prefix that would lose value
            bestGain = max(bestGain, cur);
        }
        return sum + bestGain;
    }
public:
    int maximumsSplicedArray(vector<int>& nums1, vector<int>& nums2) {
        return max(bestAfterSwap(nums1, nums2), bestAfterSwap(nums2, nums1));
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int n = a.size(), s1 = accumulate(a.begin(), a.end(), 0), s2 = accumulate(b.begin(), b.end(), 0), best = max(s1, s2);
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
        int t1 = s1, t2 = s2;
        for (int i = l; i <= r; i++) { t1 += b[i] - a[i]; t2 += a[i] - b[i]; }
        best = max({best, t1, t2});
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{60,60,60}, b{10,90,10}; ok &= Solution().maximumsSplicedArray(a, b) == 210; }
    { vector<int> a{20,40,20,70,30}, b{50,20,50,40,20}; ok &= Solution().maximumsSplicedArray(a, b) == 220; }
    { vector<int> a{7,11,13}, b{1,1,1}; ok &= Solution().maximumsSplicedArray(a, b) == 31; }
    mt19937 rng(127);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n), b(n);
        for (auto& x : a) x = 1 + rng() % 20;
        for (auto& x : b) x = 1 + rng() % 20;
        if (Solution().maximumsSplicedArray(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2321 case\n"; }
    }
    cout << (ok ? "OK 2321" : "FAIL 2321") << "\n";
}
