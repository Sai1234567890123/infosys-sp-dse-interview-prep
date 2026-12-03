// LC 3584 Maximum Product of First and Last Elements of a Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumProduct(vector<int>& nums, int m) {
        int n = nums.size();
        long long best = LLONG_MIN;
        long long mx = LLONG_MIN, mn = LLONG_MAX;    // max / min of possible first elements
        // last element at j: the first element can be any index i <= j - (m - 1)
        for (int j = m - 1; j < n; j++) {
            long long f = nums[j - (m - 1)];         // one more index becomes a legal first element
            mx = max(mx, f); mn = min(mn, f);
            // the best partner of nums[j] is the largest or the smallest first element (signs!)
            best = max({best, mx * nums[j], mn * nums[j]});
        }
        return best;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int m) {
    int n = a.size(); long long b = LLONG_MIN;
    for (int i = 0; i < n; i++) for (int j = i + m - 1; j < n; j++) b = max(b, (long long)a[i] * a[j]);
    return b;
}
int main() {
    bool ok = true;
    { vector<int> a{-1,-9,2,3,-2,-3,1}; ok &= Solution().maximumProduct(a, 1) == 81; }
    { vector<int> a{1,3,-5,5,6,-4}; ok &= Solution().maximumProduct(a, 3) == 20; }
    { vector<int> a{2,-1,2,-6,5,2,-5,7}; ok &= Solution().maximumProduct(a, 2) == 35; }
    { vector<int> a{-100000, 100000}; ok &= Solution().maximumProduct(a, 2) == -10000000000LL; }
    mt19937 rng(39);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        int m = 1 + rng() % n;
        if (Solution().maximumProduct(a, m) != brute(a, m)) ok = false;
    }
    cout << (ok ? "OK 3584" : "FAIL 3584") << "\n";
}
