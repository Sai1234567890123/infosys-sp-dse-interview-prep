// LC 2914 Minimum Number of Changes to Make Binary String Beautiful
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minChanges(string s) {
        // Any beautiful string splits into blocks "00"/"11" at even positions,
        // so each aligned pair just has to be made equal (1 change if it differs).
        int ans = 0;
        for (size_t i = 0; i < s.size(); i += 2)
            if (s[i] != s[i + 1]) ans++;
        return ans;
    }
};
// ---- tests ----
int brute(string s) {
    int n = s.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        string t(n, '0'); for (int i = 0; i < n; i++) if (m >> i & 1) t[i] = '1';
        bool good = true; int i = 0;                   // all maximal runs must have even length
        while (i < n) { int j = i; while (j < n && t[j] == t[i]) j++; if ((j - i) % 2) good = false; i = j; }
        if (!good) continue;
        int d = 0; for (int k = 0; k < n; k++) d += s[k] != t[k];
        best = min(best, d);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int e) { if (Solution().minChanges(s) != e) ok = false, cout << "FAIL 2914 ex\n"; };
    chk("1001", 2); chk("10", 1); chk("0000", 0);
    mt19937 rng(18);
    for (int t = 0; t < 300; t++) {
        int n = 2*(rng()%5+1); string s; for (int i = 0; i < n; i++) s += "01"[rng()%2];
        if (Solution().minChanges(s) != brute(s)) { ok = false; cout << "FAIL 2914 brute\n"; break; }
    }
    if (ok) cout << "OK 2914\n";
}
