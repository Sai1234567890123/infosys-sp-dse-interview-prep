// LC 552 Student Attendance Record II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int checkRecord(int n) {
        const int MOD = 1e9 + 7;
        // dp[a][l] = records so far with a absences (0..1) and ending in l consecutive lates (0..2)
        long long dp[2][3] = {{1, 0, 0}, {0, 0, 0}};
        for (int day = 0; day < n; day++) {
            long long nd[2][3] = {{0}};
            for (int a = 0; a < 2; a++)
                for (int l = 0; l < 3; l++) {
                    long long v = dp[a][l];
                    if (!v) continue;
                    nd[a][0] = (nd[a][0] + v) % MOD;                         // P: resets late streak
                    if (a == 0) nd[1][0] = (nd[1][0] + v) % MOD;             // A: only if no absence yet
                    if (l < 2) nd[a][l + 1] = (nd[a][l + 1] + v) % MOD;      // L: streak must stay < 3
                }
            memcpy(dp, nd, sizeof dp);
        }
        long long ans = 0;
        for (int a = 0; a < 2; a++) for (int l = 0; l < 3; l++) ans += dp[a][l];
        return ans % MOD;
    }
};
// ---- tests ----
int brute(int n) {
    int total = 1; for (int i = 0; i < n; i++) total *= 3; int good = 0;
    for (int m = 0; m < total; m++) {
        int x = m, a = 0, run = 0, maxRun = 0;
        for (int i = 0; i < n; i++) { int c = x % 3; x /= 3; if (c == 0) a++; if (c == 1) { run++; maxRun = max(maxRun, run); } else run = 0; }
        if (a < 2 && maxRun < 3) good++;
    }
    return good;
}
int main() {
    bool ok = true;
    vector<pair<int,int>> ex = {{2,8},{1,3},{10101,183236316}};
    for (auto& [n, e] : ex) if (Solution().checkRecord(n) != e) { ok = false; printf("FAIL 552 example n=%d\n", n); }
    for (int n = 1; n <= 10; n++) if (Solution().checkRecord(n) != brute(n)) { ok = false; printf("FAIL 552 brute n=%d\n", n); }
    if (ok) printf("OK 552\n");
}
