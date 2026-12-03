// LC 668 Kth Smallest Number in Multiplication Table
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findKthNumber(int m, int n, int k) {
        // count(x) = how many table entries are <= x; it only grows with x, so binary search x.
        auto count = [&](int x) {
            long long c = 0;
            for (int i = 1; i <= m; i++) c += min(x / i, n); // row i holds i, 2i, ..., n*i
            return c;
        };
        int lo = 1, hi = m * n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (count(mid) >= k) hi = mid;    // smallest x with count(x) >= k is a table value
            else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().findKthNumber(3, 3, 5) != 3) { ok = false; cout << "FAIL 668 ex1\n"; }
    if (Solution().findKthNumber(2, 3, 6) != 6) { ok = false; cout << "FAIL 668 ex2\n"; }
    mt19937 rng(17);
    for (int t = 0; t < 400; t++) {
        int m = rng() % 12 + 1, n = rng() % 12 + 1, k = rng() % (m * n) + 1;
        vector<int> all; for (int i = 1; i <= m; i++) for (int j = 1; j <= n; j++) all.push_back(i * j);
        sort(all.begin(), all.end());
        if (Solution().findKthNumber(m, n, k) != all[k - 1]) { ok = false; cout << "FAIL 668 brute\n"; break; }
    }
    if (Solution().findKthNumber(30000, 30000, 900000000) != 900000000) { ok = false; cout << "FAIL 668 big\n"; }
    if (ok) cout << "OK 668\n";
}
