// LC 1509 Minimum Difference Between Largest and Smallest Value in Three Moves
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDifference(vector<int>& nums) {
        int n = nums.size();
        if (n <= 4) return 0;                           // can make everything equal
        sort(nums.begin(), nums.end());
        long long best = LLONG_MAX;
        // remove i smallest and 3-i largest (changing them to fit inside the rest)
        for (int i = 0; i <= 3; i++)
            best = min(best, (long long)nums[n - 4 + i] - nums[i]);
        return (int)best;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(); if (n <= 4) return 0; long long best = LLONG_MAX;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) for (int k = j; k < n; k++) {
        long long mn = LLONG_MAX, mx = LLONG_MIN;
        for (int t = 0; t < n; t++) if (t != i && t != j && t != k) { mn = min(mn, (long long)a[t]); mx = max(mx, (long long)a[t]); }
        best = min(best, mx - mn);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{5,3,2,4}; ok &= Solution().minDifference(a) == 0; }
    { vector<int> a{1,5,0,10,14}; ok &= Solution().minDifference(a) == 1; }
    { vector<int> a{3,100,20}; ok &= Solution().minDifference(a) == 0; }
    mt19937 rng(1509);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 41) - 20;
        vector<int> b = a;
        if (Solution().minDifference(a) != brute(b)) ok = false;
    }
    cout << (ok ? "OK 1509" : "FAIL 1509") << endl;
}
