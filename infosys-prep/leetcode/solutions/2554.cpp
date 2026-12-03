// LC 2554 Maximum Number of Integers to Choose From a Range I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxCount(vector<int>& banned, int n, int maxSum) {
        unordered_set<int> ban(banned.begin(), banned.end());
        long long sum = 0;
        int cnt = 0;
        for (int x = 1; x <= n; x++) {                  // smallest numbers first keep the sum lowest
            if (ban.count(x)) continue;
            if (sum + x > maxSum) break;                // every later number is even bigger
            sum += x; cnt++;
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int> &b, int n, int ms) {
    set<int> ban(b.begin(), b.end()); int best = 0;
    for (int m = 0; m < (1 << n); m++) { long long s = 0; int c = 0; bool okk = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (ban.count(i + 1)) okk = false; s += i + 1; c++; }
        if (okk && s <= ms) best = max(best, c); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> b{1,6,5}; ok &= Solution().maxCount(b, 5, 6) == 2; }
    { vector<int> b{1,2,3,4,5,6,7}; ok &= Solution().maxCount(b, 8, 1) == 0; }
    { vector<int> b{11}; ok &= Solution().maxCount(b, 7, 50) == 7; }
    mt19937 rng(2554);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10, ms = 1 + rng() % 40, k = 1 + rng() % 5; vector<int> b(k); for (auto &x : b) x = 1 + rng() % 12;
        if (Solution().maxCount(b, n, ms) != brute(b, n, ms)) ok = false;
    }
    cout << (ok ? "OK 2554" : "FAIL 2554") << endl;
}
