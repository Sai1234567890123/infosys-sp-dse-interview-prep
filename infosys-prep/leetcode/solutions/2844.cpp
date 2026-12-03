// LC 2844 Minimum Operations to Make a Special Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperations(string num) {
        int n = num.size();
        // fallback: delete everything (-> 0), or keep a single '0'
        int best = (num.find('0') != string::npos) ? n - 1 : n;
        for (string end : {"00", "25", "50", "75"}) {
            // rightmost possible last digit, then rightmost first digit before it
            size_t j = num.rfind(end[1]);
            if (j == string::npos || j == 0) continue;
            size_t i = num.rfind(end[0], j - 1);
            if (i == string::npos) continue;
            // keep num[0..i] and num[j]; delete the (j-i-1) digits between and the n-1-j after
            best = min(best, n - (int)i - 2);
        }
        return best;
    }
};
// ---- tests ----
int brute(const string &s) {
    int n = s.size(), best = n;
    for (int m = 0; m < (1 << n); m++) {
        long long v = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) v = (v * 10 + (s[i] - '0')) % 25;
        if (v == 0) best = min(best, n - __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumOperations("2245047") == 2;
    ok &= Solution().minimumOperations("2908305") == 3;
    ok &= Solution().minimumOperations("10") == 1;
    mt19937 rng(11);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string s(n, '0');
        for (auto &c : s) c = '0' + rng() % 10;
        if (s[0] == '0' && n > 1) s[0] = '1' + rng() % 9;   // no leading zeros
        string pool = "0257"; if (rng() % 2) for (auto &c : s) if (rng() % 2) c = pool[rng() % 4];
        if (s[0] == '0' && n > 1) s[0] = '2';
        if (Solution().minimumOperations(s) != brute(s)) { ok = false; cout << "FAIL 2844 " << s << "\n"; }
    }
    cout << (ok ? "OK 2844" : "FAIL 2844") << "\n";
}
