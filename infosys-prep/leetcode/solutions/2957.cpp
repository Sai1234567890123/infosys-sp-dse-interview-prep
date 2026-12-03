// LC 2957 Remove Adjacent Almost-Equal Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int removeAlmostEqualCharacters(string word) {
        int n = word.size(), ans = 0;
        for (int i = 1; i < n; ) {
            if (abs(word[i] - word[i - 1]) <= 1) {
                // change word[i] to a letter far from both neighbours (always exists with 26 letters);
                // that also fixes the pair (i, i+1), so jump past it
                ans++;
                i += 2;
            } else {
                i++;
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& w) {   // exact DP over the letter placed at each position
    int n = w.size();
    vector<int> dp(26, 0);
    for (int c = 0; c < 26; c++) dp[c] = (w[0] - 'a' != c);
    for (int i = 1; i < n; i++) {
        vector<int> nd(26, INT_MAX);
        for (int c = 0; c < 26; c++) for (int p = 0; p < 26; p++) if (abs(c - p) > 1 && dp[p] != INT_MAX)
            nd[c] = min(nd[c], dp[p] + (w[i] - 'a' != c));
        dp = nd;
    }
    return *min_element(dp.begin(), dp.end());
}
int main() {
    bool ok = true;
    auto chk = [&](string w, int want, const char* tag) {
        int r = Solution().removeAlmostEqualCharacters(w);
        if (r != want) { ok = false; cout << "FAIL 2957 " << tag << " " << w << " got " << r << " want " << want << "\n"; }
    };
    chk("aaaaa", 2, "ex1");
    chk("abddez", 2, "ex2");
    chk("zyxyxyz", 3, "ex3");
    mt19937 rng(53);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12;
        string w(n, 'a');
        for (auto& c : w) c = (rng() % 2) ? 'a' + rng() % 4 : 'w' + rng() % 4;
        chk(w, brute(w), "brute");
    }
    cout << (ok ? "OK 2957" : "FAIL 2957") << "\n";
}
