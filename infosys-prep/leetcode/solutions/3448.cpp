// LC 3448 Count Substrings Divisible By Last Digit
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countSubstrings(string s) {
        // cnt[m][r] = number of substrings ending at the current position whose value mod m is r
        long long cnt[10][10] = {}, ans = 0;
        for (char ch : s) {
            int d = ch - '0';
            for (int m = 1; m <= 9; m++) {
                long long nxt[10] = {};
                for (int r = 0; r < m; r++) nxt[(r * 10 + d) % m] += cnt[m][r];  // append d to every old substring
                nxt[d % m]++;                                                   // the new one-digit substring
                for (int r = 0; r < m; r++) cnt[m][r] = nxt[r];
            }
            if (d != 0) ans += cnt[d][0];     // substrings ending here, divisible by their last digit d
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const string& s) {
    long long c = 0; int n = s.size();
    for (int j = 0; j < n; j++) { int d = s[j] - '0'; if (!d) continue; for (int i = 0; i <= j; i++) { int r = 0; for (int t = i; t <= j; t++) r = (r * 10 + s[t] - '0') % d; if (r == 0) c++; } }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().countSubstrings("12936") == 11;
    ok &= Solution().countSubstrings("5701283") == 18;
    ok &= Solution().countSubstrings("1010101010") == 25;
    mt19937 rng(83);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 25; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 10);
        if (Solution().countSubstrings(s) != brute(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 3448" : "FAIL 3448") << "\n";
}
