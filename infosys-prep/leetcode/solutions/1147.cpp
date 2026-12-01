// LC 1147 Longest Chunked Palindrome Decomposition
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestDecomposition(string text) {
        int n = text.size(), k = 0;
        int l = 0, r = n;                          // unsolved middle part is text[l..r)
        while (l < r) {
            bool found = false;
            for (int len = 1; 2 * len <= r - l; len++) {
                // greedily cut the SHORTEST equal prefix/suffix pair
                if (text.compare(l, len, text, r - len, len) == 0) {
                    k += 2; l += len; r -= len; found = true; break;
                }
            }
            if (!found) { k += 1; break; }         // the rest must be one middle chunk
        }
        return k;
    }
};
// ---- tests ----
int brute(const string &t, int l, int r) {   // try every first-chunk length
    if (l >= r) return 0;
    int best = 1;
    for (int len = 1; 2 * len <= r - l; len++)
        if (t.compare(l, len, t, r - len, len) == 0) best = max(best, 2 + brute(t, l + len, r - len));
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().longestDecomposition("ghiabcdefhelloadamhelloabcdefghi") == 7;
    ok &= Solution().longestDecomposition("merchant") == 1;
    ok &= Solution().longestDecomposition("antaprezatepzapreanta") == 11;
    mt19937 rng(1147);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (Solution().longestDecomposition(s) != brute(s, 0, n)) { ok = false; cout << "FAIL 1147 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 1147" : "FAIL 1147") << "\n";
}
