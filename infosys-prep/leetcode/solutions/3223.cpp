// LC 3223 Minimum Length of String After Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumLength(string s) {
        int freq[26] = {0};
        for (char c : s) freq[c - 'a']++;
        int len = 0;
        // Each operation removes two copies of one letter and needs a third copy in between,
        // so a letter with f copies can be reduced to 1 (f odd) or 2 (f even), never below.
        for (int f : freq)
            if (f > 0) len += (f % 2 == 1) ? 1 : 2;
        return len;
    }
};
// ---- tests ----
int brute(const string& s0) {
    set<string> seen{s0}; queue<string> q; q.push(s0); int best = s0.size();
    while (!q.empty()) {
        string s = q.front(); q.pop(); best = min(best, (int)s.size());
        int n = s.size();
        for (int i = 0; i < n; i++) {
            int l = -1, r = -1;
            for (int j = i - 1; j >= 0; j--) if (s[j] == s[i]) { l = j; break; }
            for (int j = i + 1; j < n; j++) if (s[j] == s[i]) { r = j; break; }
            if (l < 0 || r < 0) continue;
            string t; for (int j = 0; j < n; j++) if (j != l && j != r) t += s[j];
            if (seen.insert(t).second) q.push(t);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumLength("abaacbcbb") == 5;
    ok &= Solution().minimumLength("aa") == 2;
    mt19937 rng(97);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 9; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().minimumLength(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 3223" : "FAIL 3223") << "\n";
}
