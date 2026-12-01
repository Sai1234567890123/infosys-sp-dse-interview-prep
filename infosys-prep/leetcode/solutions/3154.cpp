// LC 3154 Find Number of Ways to Reach the K-th Stair
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int waysToReachStair(int k) {
        // after j up-moves (sizes 1,2,4,...) and d down-moves we are at 1 + (2^j - 1) - d = 2^j - d.
        // downs cannot be adjacent, so they go into the j+1 gaps around the ups: C(j+1, d) ways.
        long long C[32][32] = {};
        for (int i = 0; i < 32; i++) { C[i][0] = 1; for (int r = 1; r <= i; r++) C[i][r] = C[i - 1][r - 1] + C[i - 1][r]; }
        long long ans = 0;
        for (int j = 0; j < 31; j++) {
            long long d = (1LL << j) - k;
            if (d >= 0 && d <= j + 1) ans += C[j + 1][d];
        }
        return (int)ans;
    }
};
// ---- tests ----
long long brute(int k, long long pos, int jump, bool lastDown) {
    if (pos > k + 1) return 0;   // can never come back down far enough
    long long r = (pos == k);
    if (!lastDown && pos > 0) r += brute(k, pos - 1, jump, true);
    r += brute(k, pos + (1LL << jump), jump + 1, false);
    return r;
}
int main() {
    bool ok = true;
    if (Solution().waysToReachStair(0) != 2) { ok = false; cout << "FAIL 3154 ex1\n"; }
    if (Solution().waysToReachStair(1) != 4) { ok = false; cout << "FAIL 3154 ex2\n"; }
    for (int k = 0; k <= 300 && ok; k++)
        if (brute(k, 1, 0, false) != Solution().waysToReachStair(k)) { ok = false; cout << "FAIL 3154 brute " << k << "\n"; }
    Solution().waysToReachStair(1000000000);
    if (ok) cout << "OK 3154\n";
}
