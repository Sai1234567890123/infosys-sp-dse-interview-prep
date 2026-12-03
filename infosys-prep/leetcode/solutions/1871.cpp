// LC 1871 Jump Game VII
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size();
        vector<bool> reach(n, false);
        reach[0] = true;
        int inWindow = 0;   // how many reachable indices lie in [i - maxJump, i - minJump]
        for (int i = 1; i < n; i++) {
            if (i - minJump >= 0 && reach[i - minJump]) inWindow++;            // index entering the window
            if (i - maxJump - 1 >= 0 && reach[i - maxJump - 1]) inWindow--;    // index leaving the window
            reach[i] = s[i] == '0' && inWindow > 0;
        }
        return reach[n - 1];
    }
};
// ---- tests ----
bool brute(const string& s, int mn, int mx) {
    int n = s.size(); vector<bool> r(n, false); r[0] = true;
    for (int i = 0; i < n; i++) if (r[i]) for (int j = i + mn; j <= min(n - 1, i + mx); j++) if (s[j] == '0') r[j] = true;
    return r[n - 1];
}
int main() {
    bool ok = true;
    ok &= Solution().canReach("011010", 2, 3) == true;
    ok &= Solution().canReach("01101110", 2, 3) == false;
    mt19937 rng(137);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 12; string s = "0"; for (int i = 1; i < n; i++) s += (rng() % 3 == 0) ? '1' : '0';
        int a = 1 + rng() % (n - 1), b = a + rng() % (n - a);
        if (Solution().canReach(s, a, b) != brute(s, a, b)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1871" : "FAIL 1871") << "\n";
}
