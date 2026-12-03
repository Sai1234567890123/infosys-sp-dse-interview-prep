// LC 718 Maximum Length of Repeated Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findLength(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size(), n = nums2.size(), best = 0;
        // dp[j] (row i) = length of the common run ending at nums1[i-1] and nums2[j-1]
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= m; i++)
            for (int j = n; j >= 1; j--) {             // right to left so dp[j-1] is still the previous row
                dp[j] = nums1[i - 1] == nums2[j - 1] ? dp[j - 1] + 1 : 0;
                best = max(best, dp[j]);
            }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int best = 0;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++) { int l = 0; while (i + l < a.size() && j + l < b.size() && a[i + l] == b[j + l]) l++; best = max(best, l); }
    return best;
}
int main() {
    bool ok = true;
    vector<int> a1 = {1,2,3,2,1}, b1 = {3,2,1,4,7}, a2 = {0,0,0,0,0}, b2 = {0,0,0,0,0};
    if (Solution().findLength(a1, b1) != 3) { ok = false; cout << "FAIL 718 ex1\n"; }
    if (Solution().findLength(a2, b2) != 5) { ok = false; cout << "FAIL 718 ex2\n"; }
    mt19937 rng(26);
    for (int t = 0; t < 400 && ok; t++) {
        vector<int> a(rng() % 10 + 1), b(rng() % 10 + 1); for (auto& x : a) x = rng() % 3; for (auto& x : b) x = rng() % 3;
        if (Solution().findLength(a, b) != brute(a, b)) { ok = false; cout << "FAIL 718 brute\n"; }
    }
    if (ok) cout << "OK 718\n";
}
