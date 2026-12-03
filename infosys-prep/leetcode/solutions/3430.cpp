// LC 3430 Maximum and Minimum Sums of at Most Size K Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of pairs (a, b) with 0 <= a < x, 0 <= b < y, a + b <= s   (inclusion-exclusion)
    static long long T(long long s) { return s < 0 ? 0 : (s + 1) * (s + 2) / 2; }
    static long long pairs(long long x, long long y, long long s) {
        return T(s) - T(s - x) - T(s - y) + T(s - x - y);
    }
    // sum over subarrays of length <= k of their minimum
    long long sumOfMins(const vector<int>& a, int k) {
        int n = a.size();
        vector<int> left(n, -1), right(n, n), st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && a[st.back()] >= a[i]) { right[st.back()] = i; st.pop_back(); }
            left[i] = st.empty() ? -1 : st.back();      // previous strictly smaller
            st.push_back(i);                             // right = next smaller-or-equal
        }
        long long total = 0;
        for (int i = 0; i < n; i++) {
            // l = i - a with a < i - left[i], r = i + b with b < right[i] - i, length a + b + 1 <= k
            long long cnt = pairs(i - left[i], right[i] - i, k - 1);
            total += cnt * a[i];
        }
        return total;
    }
public:
    long long minMaxSubarraySum(vector<int>& nums, int k) {
        vector<int> neg(nums.size());
        for (size_t i = 0; i < nums.size(); i++) neg[i] = -nums[i];
        return sumOfMins(nums, k) - sumOfMins(neg, k);  // max(x) = -min(-x)
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int k) {
    long long s = 0;
    for (size_t l = 0; l < a.size(); l++) { int mn = INT_MAX, mx = INT_MIN; for (size_t r = l; r < a.size() && (int)(r - l) < k; r++) { mn = min(mn, a[r]); mx = max(mx, a[r]); s += mn + mx; } }
    return s;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3},{1,-3,1}}; vector<int> ks = {2,2}; vector<long long> out = {20,-6};
    for (int i = 0; i < 2; i++) if (Solution().minMaxSubarraySum(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 3430 ex" << i + 1 << "\n"; }
    mt19937 rng(3430);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 25 + 1, k = rng() % n + 1, V = it % 2 ? 3 : 1000000; vector<int> a(n);
        for (auto& x : a) x = (int)(rng() % (2 * V + 1)) - V;
        if (Solution().minMaxSubarraySum(a, k) != brute(a, k)) { ok = false; cout << "FAIL 3430 brute\n"; }
    }
    if (ok) cout << "OK 3430\n";
}
