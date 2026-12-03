// LC 1191 K-Concatenation Maximum Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Kadane over `reps` copies of arr; the empty subarray (sum 0) is allowed
    long long kadane(const vector<int>& arr, int reps) {
        long long best = 0, cur = 0;
        for (int r = 0; r < reps; r++)
            for (int x : arr) {
                cur = max(0LL, cur + x);
                best = max(best, cur);
            }
        return best;
    }
public:
    int kConcatenationMaxSum(vector<int>& arr, int k) {
        const long long MOD = 1e9 + 7;
        long long total = accumulate(arr.begin(), arr.end(), 0LL);
        if (k == 1) return kadane(arr, 1) % MOD;
        long long ans = kadane(arr, 2);              // best suffix + best prefix, or best inside one copy
        if (total > 0) ans += (long long)(k - 2) * total;   // full middle copies only help if total > 0
        return ans % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,2}; ok &= Solution().kConcatenationMaxSum(a, 3) == 9; }
    { vector<int> a{1,-2,1}; ok &= Solution().kConcatenationMaxSum(a, 5) == 2; }
    { vector<int> a{-1,-2}; ok &= Solution().kConcatenationMaxSum(a, 7) == 0; }
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % 6; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 21) - 10;
        vector<int> full; for (int r = 0; r < k; r++) full.insert(full.end(), a.begin(), a.end());
        long long want = 0;
        for (size_t i = 0; i < full.size(); i++) { long long s = 0; for (size_t j = i; j < full.size(); j++) { s += full[j]; want = max(want, s); } }
        if (Solution().kConcatenationMaxSum(a, k) != want % 1000000007) ok = false;
    }
    { vector<int> a(100000, 10000); ok &= Solution().kConcatenationMaxSum(a, 100000) == (int)(100000LL * 100000 * 10000 % 1000000007); }
    cout << (ok ? "OK 1191" : "FAIL 1191") << "\n";
}
