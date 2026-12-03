// LC 446 Arithmetic Slices II - Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
        int n = nums.size();
        // dp[i][d] = number of subsequences of length >= 2 ending at i with common difference d
        vector<unordered_map<long long, long long>> dp(n);
        long long total = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++) {
                long long d = (long long)nums[i] - nums[j];   // can exceed int range
                long long prev = 0;
                auto it = dp[j].find(d);
                if (it != dp[j].end()) prev = it->second;
                total += prev;              // every chain of length >= 2 at j becomes length >= 3 at i
                dp[i][d] += prev + 1;       // those chains extended, plus the new pair (j, i)
            }
        return (int)total;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) < 3) continue;
        vector<long long> t; for (int i = 0; i < n; i++) if (m >> i & 1) t.push_back(a[i]);
        bool ar = true; for (size_t k = 2; k < t.size(); k++) if (t[k] - t[k-1] != t[1] - t[0]) ar = false;
        c += ar;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4,6,8,10}; ok &= Solution().numberOfArithmeticSlices(a) == 7; }
    { vector<int> a{7,7,7,7,7}; ok &= Solution().numberOfArithmeticSlices(a) == 16; }
    { vector<int> a{INT_MIN, 0, INT_MAX}; ok &= Solution().numberOfArithmeticSlices(a) == 0; }   // diffs overflow int
    mt19937 rng(36);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 7) - 3;
        if (Solution().numberOfArithmeticSlices(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 446" : "FAIL 446") << "\n";
}
