// LC 1513 Number of Substrings With Only 1s
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSub(string s) {
        const long long MOD = 1e9 + 7;
        long long ans = 0, run = 0;   // run = length of the current block of 1s
        for (char c : s) {
            run = (c == '1') ? run + 1 : 0;
            ans = (ans + run) % MOD;  // run substrings of 1s end at this position
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    long long c = 0; int n = s.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n && s[j] == '1'; j++) c++;
    return c % 1000000007;
}
int main() {
    bool ok = true;
    ok &= Solution().numSub("0110111") == 9;
    ok &= Solution().numSub("101") == 2;
    ok &= Solution().numSub("111111") == 21;
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; string s; for (int i = 0; i < n; i++) s += "01"[rng() % 2];
        if (Solution().numSub(s) != brute(s)) ok = false;
    }
    { string big(100000, '1'); ok &= Solution().numSub(big) == (int)((100000LL * 100001 / 2) % 1000000007); }
    cout << (ok ? "OK 1513" : "FAIL 1513") << "\n";
}
