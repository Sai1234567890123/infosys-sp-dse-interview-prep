// LC 581 Shortest Unsorted Continuous Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findUnsortedSubarray(vector<int>& nums) {
        int n = nums.size(), end = -1, start = 0;
        int mx = INT_MIN;
        for (int i = 0; i < n; i++) {          // left to right: anything below the running max is out of place
            mx = max(mx, nums[i]);
            if (nums[i] < mx) end = i;         // last such index = right end of the window
        }
        int mn = INT_MAX;
        for (int i = n - 1; i >= 0; i--) {     // right to left: anything above the running min is out of place
            mn = min(mn, nums[i]);
            if (nums[i] > mn) start = i;       // last such index = left end of the window
        }
        return end == -1 ? 0 : end - start + 1;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    vector<int> b = a; sort(b.begin(), b.end());
    int l = 0, r = (int)a.size() - 1;
    while (l < (int)a.size() && a[l] == b[l]) l++;
    if (l == (int)a.size()) return 0;
    while (a[r] == b[r]) r--;
    return r - l + 1;
}
int main() {
    bool ok = true;
    { vector<int> a{2,6,4,8,10,9,15}; ok &= Solution().findUnsortedSubarray(a) == 5; }
    { vector<int> a{1,2,3,4}; ok &= Solution().findUnsortedSubarray(a) == 0; }
    { vector<int> a{1}; ok &= Solution().findUnsortedSubarray(a) == 0; }
    mt19937 rng(581);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n);
        for (auto &x : a) x = (int)(rng() % 7) - 3;
        if (rng() % 2) { sort(a.begin(), a.end()); swap(a[rng() % n], a[rng() % n]); }   // nearly sorted cases
        if (Solution().findUnsortedSubarray(a) != brute(a)) { ok = false; cout << "FAIL 581 brute\n"; }
    }
    cout << (ok ? "OK 581" : "FAIL 581") << "\n";
}
