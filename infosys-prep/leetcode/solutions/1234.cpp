// LC 1234 Replace the Substring for Balanced String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int balancedString(string s) {
        int n = s.size(), q = n / 4;
        unordered_map<char, int> out;            // counts OUTSIDE the current window
        for (char c : s) out[c]++;
        auto okOutside = [&]() { return out['Q'] <= q && out['W'] <= q && out['E'] <= q && out['R'] <= q; };
        if (okOutside()) return 0;               // already balanced
        int best = n;
        // the window can be rewritten freely; it works iff no letter outside exceeds n/4
        for (int l = 0, r = 0; r < n; r++) {
            out[s[r]]--;                         // s[r] moves into the window
            while (l <= r && okOutside()) {      // shrink while still valid
                best = min(best, r - l + 1);
                out[s[l]]++;
                l++;
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), q = n / 4, best = n;
    for (int l = 0; l <= n; l++) for (int r = l; r <= n; r++) {   // window [l, r)
        map<char, int> c;
        for (int i = 0; i < n; i++) if (i < l || i >= r) c[s[i]]++;
        bool good = true; for (auto& [ch, v] : c) if (v > q) good = false;
        if (good) best = min(best, r - l);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int want, const char* tag) {
        int r = Solution().balancedString(s);
        if (r != want) { ok = false; cout << "FAIL 1234 " << tag << " " << s << " got " << r << " want " << want << "\n"; }
    };
    chk("QWER", 0, "ex1");
    chk("QQWE", 1, "ex2");
    chk("QQQW", 2, "ex3");
    chk("QQQQ", 3, "all same");
    mt19937 rng(97);
    const string L = "QWER";
    for (int it = 0; it < 500 && ok; it++) {
        int n = 4 * (1 + rng() % 4);
        string s(n, 'Q'); for (auto& c : s) c = L[rng() % (1 + rng() % 4)];
        chk(s, brute(s), "brute");
    }
    cout << (ok ? "OK 1234" : "FAIL 1234") << "\n";
}
