// LC 2840 Check if Strings Can be Made Equal With Operations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkStrings(string s1, string s2) {
        // swaps with j - i even never move a letter between even and odd positions,
        // but inside each parity class they allow any permutation
        int cnt[2][26] = {};
        for (int i = 0; i < (int)s1.size(); i++) {
            cnt[i % 2][s1[i] - 'a']++;
            cnt[i % 2][s2[i] - 'a']--;
        }
        for (int p = 0; p < 2; p++)
            for (int c = 0; c < 26; c++) if (cnt[p][c]) return false;
        return true;
    }
};
// ---- tests ----
bool brute(string a, string b) {
    set<string> seen{a}; queue<string> q; q.push(a);
    while (!q.empty()) {
        string c = q.front(); q.pop(); if (c == b) return true;
        for (int i = 0; i < (int)c.size(); i++) for (int j = i + 2; j < (int)c.size(); j += 2) {
            string e = c; swap(e[i], e[j]); if (seen.insert(e).second) q.push(e);
        }
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().checkStrings("abcdba", "cabdab") == true;
    ok &= Solution().checkStrings("abe", "bea") == false;
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; string a, b; for (int i = 0; i < n; i++) { a += char('a' + rng() % 3); }
        b = a; shuffle(b.begin(), b.end(), rng);
        if (Solution().checkStrings(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 2840" : "FAIL 2840") << "\n";
}
