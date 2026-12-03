// LC 2981 Find Longest Special Substring That Occurs Thrice I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(string s) {
        vector<vector<int>> runs(26);   // lengths of maximal runs of each letter
        int n = s.size();
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && s[j] == s[i]) j++;
            runs[s[i] - 'a'].push_back(j - i);
            i = j;
        }
        int best = 0;
        for (auto& r : runs) {
            r.insert(r.end(), 3, 0);                     // pad so there are always 3 values
            sort(r.rbegin(), r.rend());
            int a = r[0], b = r[1], c = r[2];             // three longest runs, a >= b >= c
            best = max({best, a - 2,                      // 3 copies inside the longest run
                        min(a - 1, b),                    // 2 from the longest + 1 from the second
                        c});                              // 1 from each of the top three runs
        }
        return best > 0 ? best : -1;
    }
};
// ---- tests ----
int brute(const string& s) {
    map<string,int> cnt; int n = s.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n && s[j] == s[i]; j++) cnt[s.substr(i, j - i + 1)]++;
    int best = -1; for (auto& [k, v] : cnt) if (v >= 3) best = max(best, (int)k.size());
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().maximumLength("aaaa") == 2;
    ok &= Solution().maximumLength("abcdef") == -1;
    ok &= Solution().maximumLength("abcaba") == 1;
    mt19937 rng(12);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 20; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2 + (rng() % 5 == 0));
        if (Solution().maximumLength(s) != brute(s)) { ok = false; cout << s << "\n"; }
    }
    cout << (ok ? "OK 2981" : "FAIL 2981") << "\n";
}
