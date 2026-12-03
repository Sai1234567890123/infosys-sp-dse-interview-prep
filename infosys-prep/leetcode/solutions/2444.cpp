// LC 2444 Count Subarrays With Fixed Bounds
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        long long ans = 0;
        int lastBad = -1, lastMin = -1, lastMax = -1;   // latest index of an out-of-range value / minK / maxK
        for (int i = 0; i < (int)nums.size(); i++) {
            if (nums[i] < minK || nums[i] > maxK) lastBad = i;
            if (nums[i] == minK) lastMin = i;
            if (nums[i] == maxK) lastMax = i;
            // valid starts for subarrays ending at i: after lastBad and at or before both lastMin and lastMax
            ans += max(0, min(lastMin, lastMax) - lastBad);
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int lo, int hi) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) { int mn = INT_MAX, mx = INT_MIN; for (int j = i; j < n; j++) { mn = min(mn, a[j]); mx = max(mx, a[j]); if (mn == lo && mx == hi) c++; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,5,2,7,5}; ok &= Solution().countSubarrays(a, 1, 5) == 2; }
    { vector<int> a{1,1,1,1}; ok &= Solution().countSubarrays(a, 1, 1) == 10; }
    if (!ok) { cout << "FAIL 2444 examples\n"; return 0; }
    mt19937 rng(67);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 5;
        int lo = 1 + rng() % 5, hi = 1 + rng() % 5;
        if (Solution().countSubarrays(a, lo, hi) != brute(a, lo, hi)) { ok = false; break; }
    }
    cout << (ok ? "OK 2444" : "FAIL 2444 brute") << "\n";
}
