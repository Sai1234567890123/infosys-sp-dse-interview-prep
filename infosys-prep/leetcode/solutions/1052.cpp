// LC 1052 Grumpy Bookstore Owner
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSatisfied(vector<int>& customers, vector<int>& grumpy, int minutes) {
        int n = customers.size(), base = 0, gain = 0, bestGain = 0;
        for (int i = 0; i < n; i++) {
            if (!grumpy[i]) base += customers[i];                       // always satisfied
            if (grumpy[i]) gain += customers[i];                        // extra if the window covers i
            if (i >= minutes && grumpy[i - minutes]) gain -= customers[i - minutes];   // slide window
            bestGain = max(bestGain, gain);
        }
        return base + bestGain;
    }
};
// ---- tests ----
int brute(vector<int> c, vector<int> g, int m) { int n = c.size(), b = 0;
    for (int s = 0; s + m <= n; s++) { int t = 0; for (int i = 0; i < n; i++) if (!g[i] || (i >= s && i < s + m)) t += c[i]; b = max(b, t); } return b; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> c, vector<int> g, int m, int exp) { int r = Solution().maxSatisfied(c, g, m); if (r != exp) { ok = false; printf("FAIL 1052 got %d exp %d\n", r, exp); } };
    chk({1,0,1,2,1,1,7,5}, {0,1,0,1,0,1,0,1}, 3, 16); chk({1}, {0}, 1, 1);
    mt19937 rng(24);
    for (int t = 0; t < 400; t++) { int n = rng() % 10 + 1, m = rng() % n + 1; vector<int> c(n), g(n); for (int i = 0; i < n; i++) { c[i] = rng() % 6; g[i] = rng() % 2; } chk(c, g, m, brute(c, g, m)); }
    if (ok) puts("OK 1052");
}
