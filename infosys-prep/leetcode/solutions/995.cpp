// LC 995 Minimum Number of K Consecutive Bit Flips
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minKBitFlips(vector<int>& nums, int k) {
        int n = nums.size(), flips = 0, active = 0;   // active = flips currently covering index i
        vector<int> endsAt(n + 1, 0);                  // difference array: a flip started at i stops at i+k
        for (int i = 0; i < n; i++) {
            active -= endsAt[i];
            int bit = nums[i] ^ (active & 1);          // current value after the flips covering i
            if (bit == 0) {                            // leftmost 0: only a flip starting here can fix it
                if (i + k > n) return -1;
                flips++; active++; endsAt[i + k]++;
            }
        }
        return flips;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), start = 0; for (int i = 0; i < n; i++) start |= a[i] << i;
    int full = (1 << n) - 1; vector<int> d(1 << n, -1); queue<int> q; d[start] = 0; q.push(start);
    while (!q.empty()) { int s = q.front(); q.pop(); if (s == full) return d[s];
        for (int i = 0; i + k <= n; i++) { int t = s ^ (((1 << k) - 1) << i); if (d[t] < 0) { d[t] = d[s] + 1; q.push(t); } } }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{0,1,0}; ok &= Solution().minKBitFlips(a, 1) == 2; }
    { vector<int> a{1,1,0}; ok &= Solution().minKBitFlips(a, 2) == -1; }
    { vector<int> a{0,0,0,1,0,1,1,0}; ok &= Solution().minKBitFlips(a, 3) == 3; }
    mt19937 rng(37);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, k = 1 + rng() % n; vector<int> a(n); for (auto &x : a) x = rng() % 2;
        if (Solution().minKBitFlips(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 995" : "FAIL 995") << "\n";
}
