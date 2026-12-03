// LC 2334 Subarray With Elements Greater Than Varying Threshold
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int validSubarraySize(vector<int>& nums, int threshold) {
        int n = nums.size();
        // For each i, the widest subarray where nums[i] is the minimum is (left[i], right[i]) exclusive:
        // left = previous strictly smaller index, right = next smaller-or-equal index (monotonic stack).
        vector<int> left(n, -1), right(n, n), st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] >= nums[i]) { right[st.back()] = i; st.pop_back(); }
            left[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }
        for (int i = 0; i < n; i++) {
            long long k = right[i] - left[i] - 1;              // longest length with min = nums[i]
            // all elements > threshold/k  <=>  the minimum does:  nums[i] * k > threshold
            if ((long long)nums[i] * k > threshold) return (int)k;
        }
        return -1;
    }
};
// ---- tests ----
bool validLen(vector<int>& a, int th, int k) {
    int n = a.size();
    for (int s = 0; s + k <= n; s++) { bool good = true; for (int t = s; t < s + k; t++) if ((long long)a[t] * k <= th) { good = false; break; } if (good) return true; }
    return false;
}
bool check(vector<int>& a, int th, int r) {
    if (r != -1) return r >= 1 && r <= (int)a.size() && validLen(a, th, r);
    for (int k = 1; k <= (int)a.size(); k++) if (validLen(a, th, k)) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,4,3,1}; ok &= Solution().validSubarraySize(a, 6) == 3; }
    { vector<int> a{6,5,6,5,8}; ok &= check(a, 7, Solution().validSubarraySize(a, 7)); }
    mt19937 rng(30);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, th = 1 + rng() % 30; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 10;
        if (!check(a, th, Solution().validSubarraySize(a, th))) ok = false;
    }
    cout << (ok ? "OK 2334" : "FAIL 2334") << "\n";
}
