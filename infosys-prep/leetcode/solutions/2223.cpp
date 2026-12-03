// LC 2223 Sum of Scores of Built Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long sumScores(string s) {
        // s_i is the suffix of length i, so its score is z[n-i] (LCP of a suffix with s)
        int n = s.size();
        vector<int> z(n, 0);
        long long total = n;                     // z[0] counts as the whole string
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);   // reuse the match inside window [l, r)
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
            total += z[i];
        }
        return total;
    }
};
// ---- tests ----
long long brute(const string& s) {
    long long t = 0; int n = s.size();
    for (int i = 0; i < n; i++) { int k = 0; while (i + k < n && s[k] == s[i + k]) k++; t += k; }
    return t;
}
int main() {
    bool ok = true;
    ok &= Solution().sumScores("babab") == 9;
    ok &= Solution().sumScores("azbazbzaz") == 14;
    mt19937 rng(3);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 30; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().sumScores(s) != brute(s)) { ok = false; cout << "FAIL 2223 " << s << "\n"; }
    }
    cout << (ok ? "OK 2223" : "FAIL 2223") << endl;
}
