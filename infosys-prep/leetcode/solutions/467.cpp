// LC 467 Unique Substrings in Wraparound String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findSubstringInWraproundString(string s) {
        int best[26] = {0};          // best[c]: longest valid substring ending with letter c
        int run = 0;                 // length of the current consecutive run ending here
        for (int i = 0; i < (int)s.size(); i++) {
            if (i > 0 && (s[i] - s[i - 1] + 26) % 26 == 1) run++;   // continues "...xy" or "...za"
            else run = 1;
            int c = s[i] - 'a';
            best[c] = max(best[c], run);    // ending at c, lengths 1..run are all distinct substrings
        }
        int total = 0;
        for (int x : best) total += x;
        return total;
    }
};
// ---- tests ----
int brute(const string& s) {
    set<string> st; int n = s.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        bool okk = true; for (int k = i + 1; k <= j; k++) if ((s[k] - s[k - 1] + 26) % 26 != 1) okk = false;
        if (okk) st.insert(s.substr(i, j - i + 1));
    }
    return st.size();
}
int main() {
    bool ok = true;
    ok &= Solution().findSubstringInWraproundString("a") == 1;
    ok &= Solution().findSubstringInWraproundString("cac") == 2;
    ok &= Solution().findSubstringInWraproundString("zab") == 6;
    mt19937 rng(35);
    string al = "xyzabc";
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s(n, 'a'); for (auto& c : s) c = al[rng() % 6];
        if (Solution().findSubstringInWraproundString(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 467" : "FAIL 467") << "\n";
}
