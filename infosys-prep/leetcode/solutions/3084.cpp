// LC 3084 Count Substrings Starting and Ending with Given Character
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countSubstrings(string s, char c) {
        long long k = count(s.begin(), s.end(), c);   // positions holding c
        return k * (k + 1) / 2;                       // choose start <= end among those k positions
    }
};
// ---- tests ----
long long brute(string s, char c) {
    long long r = 0;
    for (size_t i = 0; i < s.size(); i++) for (size_t j = i; j < s.size(); j++) if (s[i] == c && s[j] == c) r++;
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().countSubstrings("abada", 'a') == 6;
    ok &= Solution().countSubstrings("zzz", 'z') == 6;
    mt19937 rng(3084);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        char c = 'a' + rng() % 3;
        if (Solution().countSubstrings(s, c) != brute(s, c)) { ok = false; cout << "FAIL 3084 brute\n"; }
    }
    ok &= Solution().countSubstrings(string(100000, 'a'), 'a') == 5000050000LL;
    cout << (ok ? "OK 3084" : "FAIL 3084") << "\n";
}
