// LC 3614 Process String with Special Operations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    char processStr(string s, long long k) {
        int n = s.size();
        vector<long long> len(n + 1, 0);             // len[i+1] = length of result after processing s[i]
        for (int i = 0; i < n; i++) {
            long long L = len[i];
            if (s[i] == '*') len[i+1] = max(0LL, L - 1);
            else if (s[i] == '#') len[i+1] = 2 * L;
            else if (s[i] == '%') len[i+1] = L;
            else len[i+1] = L + 1;
        }
        if (k >= len[n]) return '.';
        // Walk backwards, mapping position k in the result after step i to a position before step i.
        for (int i = n - 1; i >= 0; i--) {
            long long before = len[i], after = len[i+1];
            if (s[i] == '#') k %= before;                 // second copy maps onto the first
            else if (s[i] == '%') k = after - 1 - k;      // undo the reversal by mirroring
            else if (s[i] != '*' && k == after - 1) return s[i];   // k is exactly the letter added here
            // '*' or an earlier letter: positions below the new length are unchanged
        }
        return '.';
    }
};
// ---- tests ----
char brute(const string& s, long long k) {
    string r;
    for (char c : s) { if (c == '*') { if (!r.empty()) r.pop_back(); } else if (c == '#') r += r; else if (c == '%') reverse(r.begin(), r.end()); else r += c; }
    return k < (long long)r.size() ? r[k] : '.';
}
int main() {
    bool ok = true;
    ok &= Solution().processStr("a#b%*", 1) == 'a';
    ok &= Solution().processStr("cd%#*#", 3) == 'd';
    ok &= Solution().processStr("z*#", 0) == '.';
    mt19937 rng(16); const string al = "abc*#%";
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string s; int hashes = 0;
        for (int i = 0; i < n; i++) { char c = al[rng() % 6]; if (c == '#' && ++hashes > 5) c = 'a'; s += c; }
        for (int k = 0; k < 40; k++) if (Solution().processStr(s, k) != brute(s, k)) { ok = false; cout << s << " " << k << "\n"; break; }
    }
    cout << (ok ? "OK 3614" : "FAIL 3614") << "\n";
}
