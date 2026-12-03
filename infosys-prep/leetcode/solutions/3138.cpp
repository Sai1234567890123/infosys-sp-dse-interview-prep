// LC 3138 Minimum Length of Anagram Concatenation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minAnagramLength(string s) {
        int n = s.size();
        for (int len = 1; len <= n; len++) {
            if (n % len) continue;                 // blocks must tile s exactly
            array<int, 26> first{};                // letter counts of the first block
            for (int i = 0; i < len; i++) first[s[i] - 'a']++;
            bool ok = true;
            for (int st = len; st < n && ok; st += len) {
                array<int, 26> cnt{};
                for (int i = st; i < st + len; i++) cnt[s[i] - 'a']++;
                ok = cnt == first;                 // every block must be an anagram of the first
            }
            if (ok) return len;
        }
        return n;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size();
    for (int d = 1; d <= n; d++) if (n % d == 0) {
        string f = s.substr(0, d); sort(f.begin(), f.end()); bool g = true;
        for (int i = d; i < n; i += d) { string t = s.substr(i, d); sort(t.begin(), t.end()); if (t != f) g = false; }
        if (g) return d;
    }
    return n;
}
int main() {
    bool ok = true;
    ok &= Solution().minAnagramLength("abba") == 2;
    ok &= Solution().minAnagramLength("cdef") == 4;
    ok &= Solution().minAnagramLength("abcbcacabbaccba") == 3;
    if (!ok) { cout << "FAIL 3138 examples\n"; return 0; }
    mt19937 rng(139);
    for (int it = 0; it < 500; it++) {
        // build from shuffled copies of a base block so small answers actually occur
        int L = 1 + rng() % 4, k = 1 + rng() % 4; string base(L, 'a'); for (auto& c : base) c = 'a' + rng() % 3;
        string s; for (int j = 0; j < k; j++) { string t = base; shuffle(t.begin(), t.end(), rng); s += t; }
        if (rng() % 4 == 0) s[rng() % s.size()] = 'a' + rng() % 3;
        if (Solution().minAnagramLength(s) != brute(s)) { ok = false; break; }
    }
    cout << (ok ? "OK 3138" : "FAIL 3138 brute") << "\n";
}
