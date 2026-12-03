// LC 3563 Lexicographically Smallest String After Adjacent Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string lexicographicallySmallestString(string s) {
        int n = s.size();
        auto adj = [&](char a, char b) { int d = abs(a - b); return d == 1 || d == 25; };  // circular neighbours
        // gone[i][j]: can the piece s[i..j-1] (half-open) be deleted completely?
        vector<vector<char>> gone(n + 1, vector<char>(n + 1, 0));
        for (int i = 0; i <= n; i++) gone[i][i] = 1;                 // empty piece
        for (int len = 2; len <= n; len += 2)
            for (int i = 0; i + len <= n; i++) {
                int j = i + len;                                       // piece s[i..j-1]
                // s[i] is removed together with some s[k]; inside and after must vanish on their own
                for (int k = i + 1; k < j && !gone[i][j]; k += 2)
                    if (adj(s[i], s[k]) && gone[i + 1][k] && gone[k + 1][j]) gone[i][j] = 1;
            }
        // best[i] = smallest string reachable from suffix s[i..]
        vector<string> best(n + 1);
        for (int i = n - 1; i >= 0; i--) {
            best[i] = s[i] + best[i + 1];                              // keep s[i]
            for (int j = i + 2; j <= n; j += 2)                        // delete s[i..j-1] entirely
                if (gone[i][j] && best[j] < best[i]) best[i] = best[j];
        }
        return best[0];
    }
};
// ---- tests ----
string brute(const string& s) {   // explore every reachable string
    set<string> seen{s}; queue<string> q; q.push(s); string res = s;
    while (!q.empty()) {
        string t = q.front(); q.pop(); res = min(res, t);
        for (size_t i = 0; i + 1 < t.size(); i++) {
            int d = abs(t[i] - t[i + 1]);
            if (d == 1 || d == 25) { string u = t.substr(0, i) + t.substr(i + 2); if (seen.insert(u).second) q.push(u); }
        }
    }
    return res;
}
int main() {
    bool ok = true;
    ok &= Solution().lexicographicallySmallestString("abc") == "a";
    ok &= Solution().lexicographicallySmallestString("bcda") == "";
    ok &= Solution().lexicographicallySmallestString("zdce") == "zdce";
    { string s; for (int i = 0; i < 250; i++) s += "ab"[i % 2]; ok &= Solution().lexicographicallySmallestString(s) == ""; }
    mt19937 rng(31);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 11; string s; const string al = "abcdz";
        for (int i = 0; i < n; i++) s += al[rng() % al.size()];
        if (Solution().lexicographicallySmallestString(s) != brute(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 3563" : "FAIL 3563") << "\n";
}
