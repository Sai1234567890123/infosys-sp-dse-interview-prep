// LC 3287 Find the Maximum Sequence Value of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // res[i] = set of OR values reachable by picking exactly k elements from a[0..i]
    vector<bitset<128>> reachable(const vector<int>& a, int k) {
        int n = a.size();
        vector<bitset<128>> dp(k + 1), res(n);
        dp[0][0] = 1;                                   // picking nothing gives OR 0
        for (int i = 0; i < n; i++) {
            for (int j = min(i + 1, k); j >= 1; j--)    // backwards: use a[i] at most once
                for (int v = 0; v < 128; v++)
                    if (dp[j - 1][v]) dp[j][v | a[i]] = 1;
            res[i] = dp[k];
        }
        return res;
    }
public:
    int maxValue(vector<int>& nums, int k) {
        int n = nums.size();
        vector<bitset<128>> pre = reachable(nums, k);
        vector<int> rev(nums.rbegin(), nums.rend());
        vector<bitset<128>> suf = reachable(rev, k);    // suf[n-1-i] covers nums[i..n-1]
        int best = 0;
        // first k picks come from nums[0..i], last k from nums[i+1..n-1]
        for (int i = k - 1; i + k < n; i++) {
            const bitset<128>& A = pre[i];
            const bitset<128>& B = suf[n - 2 - i];
            for (int x = 0; x < 128; x++) if (A[x])
                for (int y = 0; y < 128; y++) if (B[y]) best = max(best, x ^ y);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != 2 * k) continue;
        int c = 0, o1 = 0, o2 = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (c < k) o1 |= a[i]; else o2 |= a[i]; c++; }
        best = max(best, o1 ^ o2);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a = {2,6,7}; if (Solution().maxValue(a, 1) != 5) { ok = false; cout << "FAIL 3287 ex1\n"; } }
    { vector<int> a = {4,2,5,6,7}; if (Solution().maxValue(a, 2) != 2) { ok = false; cout << "FAIL 3287 ex2\n"; } }
    mt19937 rng(29);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 11 + 2; vector<int> a(n); for (auto& x : a) x = rng() % 127 + 1; int k = rng() % (n / 2) + 1;
        if (Solution().maxValue(a, k) != brute(a, k)) { ok = false; cout << "FAIL 3287 brute\n"; }
    }
    { vector<int> a(400); for (auto& x : a) x = rng() % 127 + 1; auto t0 = clock(); Solution().maxValue(a, 100); Solution().maxValue(a, 200);
      if ((double)(clock() - t0) / CLOCKS_PER_SEC > 1.0) { ok = false; cout << "FAIL 3287 slow\n"; } }
    if (ok) cout << "OK 3287\n";
}
