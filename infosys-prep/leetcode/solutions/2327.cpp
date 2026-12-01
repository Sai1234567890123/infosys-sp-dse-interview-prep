// LC 2327 Number of People Aware of a Secret
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int peopleAwareOfSecret(int n, int delay, int forget) {
        const long long MOD = 1e9 + 7;
        vector<long long> learn(n + 1, 0);           // learn[d] = people who learn the secret on day d
        learn[1] = 1;
        long long sharing = 0;                       // people able to share today
        for (int d = 2; d <= n; d++) {
            if (d - delay >= 1) sharing = (sharing + learn[d - delay]) % MOD;            // start sharing
            if (d - forget >= 1) sharing = (sharing - learn[d - forget] + MOD) % MOD;    // forgot today
            learn[d] = sharing;
        }
        long long ans = 0;
        for (int d = max(1, n - forget + 1); d <= n; d++) ans = (ans + learn[d]) % MOD;  // not yet forgotten
        return (int)ans;
    }
};
// ---- tests ----
long long brute(int n, int delay, int forget) {   // list of each person's learning day
    vector<int> p = {1};
    for (int d = 2; d <= n; d++) { int add = 0; for (int x : p) if (d - x >= delay && d - x < forget) add++; for (int i = 0; i < add; i++) p.push_back(d); }
    long long c = 0; for (int x : p) if (n - x < forget) c++; return c;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.peopleAwareOfSecret(6, 2, 4) == 5;
    ok &= sol.peopleAwareOfSecret(4, 1, 3) == 6;
    for (int n = 2; n <= 12; n++) for (int f = 2; f <= n; f++) for (int dl = 1; dl < f; dl++)
        if (sol.peopleAwareOfSecret(n, dl, f) != brute(n, dl, f)) ok = false;
    puts(ok ? "OK 2327" : "FAIL 2327");
}
