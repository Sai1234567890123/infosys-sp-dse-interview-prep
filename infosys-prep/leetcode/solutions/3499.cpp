// LC 3499 Maximize Active Section with Trade I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxActiveSectionsAfterTrade(string s) {
        int ones = 0;
        vector<int> zeros;                           // lengths of the blocks of '0', left to right
        for (int i = 0; i < (int)s.size();) {
            int j = i;
            while (j < (int)s.size() && s[j] == s[i]) j++;
            if (s[i] == '1') ones += j - i; else zeros.push_back(j - i);
            i = j;
        }
        // the trade erases one 1-block lying between two 0-blocks; the three merge
        // into one 0-block that then becomes all 1s: gain = sum of the two 0-blocks
        int gain = 0;
        for (int i = 0; i + 1 < (int)zeros.size(); i++) gain = max(gain, zeros[i] + zeros[i + 1]);
        return ones + gain;
    }
};
// ---- tests ----
int brute(string s) {   // try every trade literally on t = 1 + s + 1
    string t = "1" + s + "1"; int n = t.size();
    int best = count(s.begin(), s.end(), '1');
    for (int a = 1; a < n - 1; a++) for (int b = a; b < n - 1; b++) {
        bool ok = t[a - 1] == '0' && t[b + 1] == '0'; for (int i = a; i <= b && ok; i++) ok = t[i] == '1';
        if (!ok) continue;
        string u = t; for (int i = a; i <= b; i++) u[i] = '0';
        for (int c = 1; c < n - 1; c++) for (int d = c; d < n - 1; d++) {
            bool ok2 = u[c - 1] == '1' && u[d + 1] == '1'; for (int i = c; i <= d && ok2; i++) ok2 = u[i] == '0';
            if (!ok2) continue;
            string w = u; for (int i = c; i <= d; i++) w[i] = '1';
            best = max(best, (int)count(w.begin() + 1, w.end() - 1, '1'));
        }
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.maxActiveSectionsAfterTrade("01") == 1;
    ok &= sol.maxActiveSectionsAfterTrade("0100") == 4;
    ok &= sol.maxActiveSectionsAfterTrade("1000100") == 7;
    ok &= sol.maxActiveSectionsAfterTrade("01010") == 4;
    mt19937 rng(3499);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; string s; for (int i = 0; i < n; i++) s += '0' + rng() % 2;
        if (sol.maxActiveSectionsAfterTrade(s) != brute(s)) { ok = false; cout << s << "\n"; }
    }
    puts(ok ? "OK 3499" : "FAIL 3499");
}
