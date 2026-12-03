// LC 1493 Longest Subarray of 1's After Deleting One Element
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size(), l = 0, zeros = 0, best = 0;
        for (int r = 0; r < n; r++) {
            zeros += nums[r] == 0;
            while (zeros > 1) zeros -= nums[l++] == 0;   // window may hold at most one zero
            best = max(best, r - l);                     // window length minus the deleted element
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int d = 0; d < n; d++) {
        int run = 0;
        for (int i = 0; i < n; i++) { if (i == d) continue; run = a[i] ? run + 1 : 0; best = max(best, run); }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,0,1}; ok &= Solution().longestSubarray(a) == 3; }
    { vector<int> a{0,1,1,1,0,1,1,0,1}; ok &= Solution().longestSubarray(a) == 5; }
    { vector<int> a{1,1,1}; ok &= Solution().longestSubarray(a) == 2; }
    if (!ok) { cout << "FAIL 1493 examples\n"; return 0; }
    mt19937 rng(13);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 3 ? 1 : 0;
        if (Solution().longestSubarray(a) != brute(a)) { ok = false; break; }
    }
    cout << (ok ? "OK 1493" : "FAIL 1493 brute") << "\n";
}
