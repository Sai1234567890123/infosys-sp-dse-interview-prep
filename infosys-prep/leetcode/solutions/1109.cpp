// LC 1109 Corporate Flight Bookings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> diff(n + 1, 0);              // difference array, 0-indexed flights
        for (auto& b : bookings) {
            diff[b[0] - 1] += b[2];              // start adding seats at first
            diff[b[1]] -= b[2];                  // stop after last
        }
        vector<int> ans(n);
        int run = 0;
        for (int i = 0; i < n; i++) ans[i] = run += diff[i];  // prefix sum restores totals
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> b{{1,2,10},{2,3,20},{2,5,25}}; ok &= Solution().corpFlightBookings(b,5) == vector<int>{10,55,45,25,25}; }
    { vector<vector<int>> b{{1,2,10},{2,2,15}}; ok &= Solution().corpFlightBookings(b,2) == vector<int>{10,25}; }
    mt19937 rng(4);
    for (int t = 0; t < 300 && ok; t++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 6; vector<vector<int>> b(m); vector<int> e(n, 0);
        for (auto& v : b) { int l = 1 + rng() % n, r = l + rng() % (n - l + 1), s = 1 + rng() % 10; v = {l, r, s}; for (int i = l; i <= r; i++) e[i-1] += s; }
        ok &= Solution().corpFlightBookings(b, n) == e;
    }
    puts(ok ? "OK 1109" : "FAIL 1109");
}
