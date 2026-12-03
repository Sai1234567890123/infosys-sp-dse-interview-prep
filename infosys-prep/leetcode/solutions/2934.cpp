// LC 2934 Minimum Operations to Maximize Last Elements in Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // swaps needed when the last values are fixed to a (nums1) and b (nums2); -1 if impossible
    int need(vector<int>& x, vector<int>& y, int a, int b) {
        int cnt = 0;
        for (int i = 0; i + 1 < (int)x.size(); i++) {
            if (x[i] <= a && y[i] <= b) continue;          // fine as is
            if (y[i] <= a && x[i] <= b) cnt++;             // fine after a swap
            else return -1;
        }
        return cnt;
    }
public:
    int minOperations(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int r1 = need(nums1, nums2, nums1[n - 1], nums2[n - 1]);        // keep the last pair
        int r2 = need(nums1, nums2, nums2[n - 1], nums1[n - 1]);        // swap the last pair
        if (r2 != -1) r2++;
        if (r1 == -1) return r2;
        if (r2 == -1) return r1;
        return min(r1, r2);
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {
    int n = a.size(), best = -1;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> x = a, y = b;
        for (int i = 0; i < n; i++) if (m >> i & 1) swap(x[i], y[i]);
        if (*max_element(x.begin(), x.end()) == x[n - 1] && *max_element(y.begin(), y.end()) == y[n - 1]) {
            int c = __builtin_popcount(m); if (best == -1 || c < best) best = c;
        }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,7}, b{4,5,3}; ok &= Solution().minOperations(a, b) == 1; }
    { vector<int> a{2,3,4,5,9}, b{8,8,4,4,4}; ok &= Solution().minOperations(a, b) == 2; }
    { vector<int> a{1,5,4}, b{2,5,3}; ok &= Solution().minOperations(a, b) == -1; }
    mt19937 rng(2934);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n), b(n); for (int i = 0; i < n; i++) a[i] = 1 + rng() % 6, b[i] = 1 + rng() % 6;
        if (Solution().minOperations(a, b) != brute(a, b)) { ok = false; cout << "FAIL 2934 brute\n"; }
    }
    cout << (ok ? "OK 2934" : "FAIL 2934") << "\n";
}
