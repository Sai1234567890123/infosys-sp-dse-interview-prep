// LC 3144 Minimum Substring Partition of Equal Character Frequency
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSubstringsInPartition(string s) {
        int n = s.size();
        vector<int> dp(n + 1, INT_MAX);                // dp[i] = min pieces for prefix s[0..i-1]
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            int cnt[26] = {0}, distinct = 0, maxf = 0;
            for (int j = i - 1; j >= 0; j--) {         // grow the last piece s[j..i-1] to the left
                int c = s[j] - 'a';
                if (cnt[c]++ == 0) distinct++;
                maxf = max(maxf, cnt[c]);
                // balanced <=> every present letter has the max count <=> maxf * distinct == length
                if (maxf * distinct == i - j && dp[j] != INT_MAX)
                    dp[i] = min(dp[i], dp[j] + 1);
            }
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(); vector<int> dp(n + 1, 1e9); dp[0] = 0;
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) {
        map<char,int> c; for (int t = j; t < i; t++) c[s[t]]++;
        set<int> vals; for (auto& [ch, v] : c) vals.insert(v);
        if (vals.size() == 1) dp[i] = min(dp[i], dp[j] + 1);
    }
    return dp[n];
}
int main() {
    bool ok = true;
    auto check = [&](string s, int exp, const char* name) {
        int r = Solution().minimumSubstringsInPartition(s); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check("fabccddg", 3, "ex1");
    check("abababaccddb", 2, "ex2");
    mt19937 rng(3144);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        check(s, brute(s), "brute");
    }
    cout << (ok ? "OK 3144" : "FAIL 3144") << "\n";
}
