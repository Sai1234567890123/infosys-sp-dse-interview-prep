// LC 1521 Find a Value of a Mysterious Function Closest to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int closestToTarget(vector<int>& arr, int target) {
        // func(arr, l, r) is the bitwise AND of arr[l..r]
        int ans = INT_MAX;
        vector<int> ends;                          // distinct ANDs of subarrays ending at the previous index
        for (int x : arr) {
            vector<int> nxt{x};
            for (int v : ends) {
                int w = v & x;                     // extend each old subarray by x
                if (w != nxt.back()) nxt.push_back(w);   // values only drop bits, so duplicates are adjacent
            }
            for (int v : nxt) ans = min(ans, abs(v - target));
            ends = nxt;                            // at most ~20 values: each new one loses a bit
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int t) {
    int best = INT_MAX;
    for (size_t l = 0; l < a.size(); l++) { int v = -1; for (size_t r = l; r < a.size(); r++) { v &= a[r]; best = min(best, abs(v - t)); } }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{9,12,3,7,15}; if (Solution().closestToTarget(a, 5) != 2) ok = false; }
    { vector<int> a{1000000,1000000,1000000}; if (Solution().closestToTarget(a, 1) != 999999) ok = false; }
    { vector<int> a{1,2,4,8,16}; if (Solution().closestToTarget(a, 0) != 0) ok = false; }
    mt19937 rng(73);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 64; int t = rng() % 80;
        if (brute(a, t) != Solution().closestToTarget(a, t)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1521" : "FAIL 1521") << "\n";
}
