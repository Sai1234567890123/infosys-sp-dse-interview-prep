// LC 2369 Check if There is a Valid Partition For The Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validPartition(vector<int>& nums) {
        int n = nums.size();
        vector<bool> dp(n + 1, false);     // dp[i]: first i elements can be partitioned validly
        dp[0] = true;
        for (int i = 2; i <= n; i++) {
            int a = nums[i - 1], b = nums[i - 2];
            if (dp[i - 2] && a == b) dp[i] = true;                    // last block: two equal
            if (i >= 3 && dp[i - 3]) {
                int c = nums[i - 3];
                if (c == b && b == a) dp[i] = true;                   // three equal
                if (b == c + 1 && a == b + 1) dp[i] = true;           // three consecutive increasing
            }
        }
        return dp[n];
    }
};
// ---- tests ----
bool brute(vector<int>& a, int i) {
    int n = a.size(); if (i == n) return true;
    if (i + 2 <= n && a[i] == a[i + 1] && brute(a, i + 2)) return true;
    if (i + 3 <= n && ((a[i] == a[i + 1] && a[i + 1] == a[i + 2]) || (a[i + 1] == a[i] + 1 && a[i + 2] == a[i] + 2)) && brute(a, i + 3)) return true;
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{4,4,4,5,6}; ok &= Solution().validPartition(a) == true; }
    { vector<int> a{1,1,1,2}; ok &= Solution().validPartition(a) == false; }
    mt19937 rng(113);
    int trues = 0;
    for (int it = 0; it < 600 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3;
        bool b = brute(a, 0); trues += b;
        if (Solution().validPartition(a) != b) { ok = false; cout << "FAIL 2369 case\n"; }
    }
    cout << (ok ? "OK 2369" : "FAIL 2369") << "\n";
}
