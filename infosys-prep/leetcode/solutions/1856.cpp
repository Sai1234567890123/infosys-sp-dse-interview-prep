// LC 1856 Maximum Subarray Min-Product
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSumMinProduct(vector<int>& nums) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);                 // pre[i] = sum of nums[0..i-1]
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        long long best = 0;
        vector<int> st;                                  // indices with increasing values
        for (int i = 0; i <= n; i++) {
            int cur = (i == n) ? 0 : nums[i];            // sentinel 0 flushes the stack at the end
            while (!st.empty() && nums[st.back()] >= cur) {
                int j = st.back(); st.pop_back();        // nums[j] is the minimum of (left, i)
                int left = st.empty() ? 0 : st.back() + 1;
                best = max(best, nums[j] * (pre[i] - pre[left]));   // widest window where j is the min
            }
            st.push_back(i);
        }
        return (int)(best % 1000000007);                 // maximise first, take modulo only at the end
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long best = 0;
    for (size_t i = 0; i < a.size(); i++) { long long s = 0, mn = LLONG_MAX; for (size_t j = i; j < a.size(); j++) { s += a[j]; mn = min(mn, (long long)a[j]); best = max(best, s * mn); } }
    return best % 1000000007;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,2}; ok &= Solution().maxSumMinProduct(a) == 14; }
    { vector<int> a{2,3,3,1,2}; ok &= Solution().maxSumMinProduct(a) == 18; }
    { vector<int> a{3,1,5,6,4,2}; ok &= Solution().maxSumMinProduct(a) == 60; }
    mt19937 rng(4);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % (it % 2 ? 6 : 10000000);
        if (Solution().maxSumMinProduct(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 1856" : "FAIL 1856") << "\n";
}
