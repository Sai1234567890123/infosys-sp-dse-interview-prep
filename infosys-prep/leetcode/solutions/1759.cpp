// LC 1759 Count Number of Homogenous Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countHomogenous(string s) {
        const long long MOD = 1e9 + 7;
        long long ans = 0, run = 0;   // run = length of the same-letter block ending at i
        for (int i = 0; i < (int)s.size(); i++) {
            run = (i > 0 && s[i] == s[i - 1]) ? run + 1 : 1;
            ans = (ans + run) % MOD;  // 'run' homogenous substrings end at i
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    long long c = 0; int n = s.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n && s[j] == s[i]; j++) c++;
    return c % 1000000007;
}
int main() {
    bool ok = true;
    ok &= Solution().countHomogenous("abbcccaa") == 13;
    ok &= Solution().countHomogenous("xy") == 2;
    ok &= Solution().countHomogenous("zzzzz") == 15;
    mt19937 rng(47);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; string s; for (int i = 0; i < n; i++) s += "ab"[rng() % 2];
        if (Solution().countHomogenous(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1759" : "FAIL 1759") << "\n";
}
