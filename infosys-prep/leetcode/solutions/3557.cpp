// LC 3557 Find Maximum Number of Non Intersecting Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSubstrings(string word) {
        // Interval scheduling: always take the valid substring that ENDS earliest,
        // then start fresh after it.
        vector<int> first(26, -1);        // earliest index of each letter since the last cut
        int ans = 0;
        for (int i = 0; i < (int)word.size(); i++) {
            int c = word[i] - 'a';
            if (first[c] == -1) first[c] = i;
            else if (i - first[c] + 1 >= 4) {   // word[first..i] starts and ends with c, length >= 4
                ans++;
                fill(first.begin(), first.end(), -1);   // nothing before i+1 may be reused
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& w) {
    int n = w.size();
    vector<int> dp(n + 1, 0);   // dp[i] = best answer for prefix of length i
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1];
        for (int j = 1; j + 3 <= i; j++) if (w[j - 1] == w[i - 1]) dp[i] = max(dp[i], dp[j - 1] + 1);
    }
    return dp[n];
}
int main() {
    bool ok = true;
    auto chk = [&](string w, int want, const char* tag) {
        int r = Solution().maxSubstrings(w);
        if (r != want) { ok = false; cout << "FAIL 3557 " << tag << " " << w << " got " << r << " want " << want << "\n"; }
    };
    chk("abcdeafdef", 2, "ex1");
    chk("bcdaaaab", 1, "ex2");
    mt19937 rng(47);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 20, a = 1 + rng() % 4;
        string w(n, 'a'); for (auto& c : w) c = 'a' + rng() % a;
        chk(w, brute(w), "brute");
    }
    cout << (ok ? "OK 3557" : "FAIL 3557") << "\n";
}
