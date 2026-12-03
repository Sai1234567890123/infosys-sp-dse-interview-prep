// LC 1492 The kth Factor of n
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthFactor(int n, int k) {
        // factors come in pairs (i, n/i) with i <= sqrt(n)
        int i = 1;
        for (; i * i <= n; i++)                      // small factors in increasing order
            if (n % i == 0 && --k == 0) return i;
        for (i--; i >= 1; i--) {                     // matching large factors n/i, also increasing
            if (n % i != 0 || i * i == n) continue;  // a perfect-square root was already counted
            if (--k == 0) return n / i;
        }
        return -1;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().kthFactor(12, 3) == 3;
    ok &= Solution().kthFactor(7, 2) == 7;
    ok &= Solution().kthFactor(4, 4) == -1;
    for (int n = 1; n <= 1000 && ok; n++) {
        vector<int> f; for (int d = 1; d <= n; d++) if (n % d == 0) f.push_back(d);
        for (int k = 1; k <= n; k++) {
            int want = k <= (int)f.size() ? f[k - 1] : -1;
            if (Solution().kthFactor(n, k) != want) { ok = false; break; }
        }
    }
    cout << (ok ? "OK 1492" : "FAIL 1492") << "\n";
}
