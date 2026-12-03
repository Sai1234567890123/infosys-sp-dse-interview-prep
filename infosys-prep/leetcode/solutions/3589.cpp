// LC 3589 Count Prime-Gap Balanced Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int primeSubarray(vector<int>& nums, int k) {
        const int MX = 50001;
        vector<char> comp(MX, 0); comp[0] = comp[1] = 1;     // sieve: comp[x] = 1 if x is not prime
        for (int i = 2; (long long)i * i < MX; i++) if (!comp[i]) for (int j = i * i; j < MX; j += i) comp[j] = 1;
        int n = nums.size(), l = 0;
        deque<int> mx, mn;                                   // indices of primes in window, values decreasing / increasing
        int last = -1, prevLast = -1;                        // positions of the last two primes seen
        long long cnt = 0;
        for (int r = 0; r < n; r++) {
            if (!comp[nums[r]]) {
                while (!mx.empty() && nums[mx.back()] <= nums[r]) mx.pop_back();
                while (!mn.empty() && nums[mn.back()] >= nums[r]) mn.pop_back();
                mx.push_back(r); mn.push_back(r);
                prevLast = last; last = r;
                while (nums[mx.front()] - nums[mn.front()] > k) {   // shrink until primes fit within k
                    l++;
                    if (mx.front() < l) mx.pop_front();
                    if (mn.front() < l) mn.pop_front();
                }
            }
            // start i must be in [l, prevLast] so that [i, r] holds at least two primes
            if (prevLast >= l) cnt += prevLast - l + 1;
        }
        return (int)cnt;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    auto isp = [](int x) { if (x < 2) return false; for (int d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; };
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) { int cnt = 0, mx = INT_MIN, mn = INT_MAX;
        for (int j = i; j < n; j++) { if (isp(a[j])) { cnt++; mx = max(mx, a[j]); mn = min(mn, a[j]); } if (cnt >= 2 && mx - mn <= k) c++; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().primeSubarray(a, 1) == 2; }
    { vector<int> a{2,3,5,7}; ok &= Solution().primeSubarray(a, 3) == 4; }
    if (!ok) { cout << "FAIL 3589 examples\n"; return 0; }
    mt19937 rng(11);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 14; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 30;
        int k = rng() % 20;
        if (Solution().primeSubarray(a, k) != brute(a, k)) { cout << "FAIL 3589 brute\n"; return 0; }
    }
    cout << "OK 3589\n";
}
