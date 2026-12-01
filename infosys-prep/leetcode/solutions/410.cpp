// LC 410 Split Array Largest Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // fewest pieces needed so that every piece sum <= cap (greedy: extend a piece until it would overflow)
    int piecesNeeded(const vector<int>& nums, long long cap) {
        int pieces = 1; long long cur = 0;
        for (int x : nums) {
            if (cur + x > cap) { pieces++; cur = 0; }
            cur += x;
        }
        return pieces;
    }
public:
    int splitArray(vector<int>& nums, int k) {
        long long lo = *max_element(nums.begin(), nums.end());     // a piece holds at least the biggest element
        long long hi = accumulate(nums.begin(), nums.end(), 0LL);  // one piece holds everything
        while (lo < hi) {                                          // smallest cap that needs <= k pieces
            long long mid = (lo + hi) / 2;
            if (piecesNeeded(nums, mid) <= k) hi = mid; else lo = mid + 1;
        }
        return (int)lo;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) { // partition DP
    int n = a.size(); vector<vector<long long>> d(k + 1, vector<long long>(n + 1, LLONG_MAX)); d[0][0] = 0;
    for (int p = 1; p <= k; p++) for (int i = 1; i <= n; i++) { long long s = 0;
        for (int j = i; j >= 1; j--) { s += a[j - 1]; if (d[p - 1][j - 1] != LLONG_MAX) d[p][i] = min(d[p][i], max(d[p - 1][j - 1], s)); } }
    return d[k][n];
}
int main() {
    bool ok = true;
    vector<int> a = {7,2,5,10,8}, b = {1,2,3,4,5};
    if (Solution().splitArray(a, 2) != 18) { ok = false; cout << "FAIL 410 ex1\n"; }
    if (Solution().splitArray(b, 2) != 9) { ok = false; cout << "FAIL 410 ex2\n"; }
    mt19937 rng(35);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (auto& x : v) x = rng() % 10;
        if (Solution().splitArray(v, k) != brute(v, k)) { ok = false; cout << "FAIL 410 brute\n"; }
    }
    if (ok) cout << "OK 410\n";
}
