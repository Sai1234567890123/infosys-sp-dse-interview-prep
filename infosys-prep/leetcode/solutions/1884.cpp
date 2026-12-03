// LC 1884 Egg Drop With 2 Eggs and N Floors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int twoEggDrop(int n) {
        // with m moves: first drop at floor m, then m-1 floors higher, ... covers m+(m-1)+...+1 floors
        int m = 0, covered = 0;
        while (covered < n) { m++; covered += m; }
        return m;
    }
};
// ---- tests ----
int dpEgg(int n) {   // dp[f] = min moves with 2 eggs and f floors; with 1 egg it is f
    vector<int> d(n + 1, 0);
    for (int f = 1; f <= n; f++) { d[f] = INT_MAX; for (int x = 1; x <= f; x++) d[f] = min(d[f], 1 + max(x - 1, d[f - x])); }
    return d[n];
}
int main() {
    bool ok = true;
    ok &= Solution().twoEggDrop(2) == 2;
    ok &= Solution().twoEggDrop(100) == 14;
    for (int n = 1; n <= 300 && ok; n++) ok &= Solution().twoEggDrop(n) == dpEgg(n);
    cout << (ok ? "OK 1884" : "FAIL 1884") << endl;
}
