// LC 2401 Longest Nice Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestNiceSubarray(vector<int>& nums) {
        int used = 0, l = 0, best = 0;            // used = OR of the window; bits never overlap inside it
        for (int r = 0; r < (int)nums.size(); r++) {
            while (used & nums[r]) used ^= nums[l++];   // shrink until nums[r] shares no bit
            used |= nums[r];
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), best = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        bool ok = true; for (int x = i; x <= j && ok; x++) for (int y = x + 1; y <= j; y++) if (a[x] & a[y]) { ok = false; break; }
        if (ok) best = max(best, j - i + 1);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,8,48,10}; ok &= Solution().longestNiceSubarray(a) == 3; }
    { vector<int> a{3,1,5,11,13}; ok &= Solution().longestNiceSubarray(a) == 1; }
    mt19937 rng(37);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 63;
        if (rng() % 2) for (auto& x : a) x = 1 << (rng() % 6);
        if (Solution().longestNiceSubarray(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2401" : "FAIL 2401") << "\n";
}
