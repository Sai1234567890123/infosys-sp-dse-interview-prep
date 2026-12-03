// LC 3335 Total Characters in String After Transformations I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lengthAfterTransformations(string s, int t) {
        const long long MOD = 1e9 + 7;
        // only the count of each letter matters, not the order
        vector<long long> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        for (int step = 0; step < t; step++) {
            vector<long long> nxt(26, 0);
            for (int c = 0; c < 25; c++) nxt[c + 1] = cnt[c];   // 'a'..'y' -> next letter
            nxt[0] = cnt[25];                                    // 'z' -> "ab"
            nxt[1] = (nxt[1] + cnt[25]) % MOD;
            cnt = nxt;
        }
        long long total = 0;
        for (long long v : cnt) total = (total + v) % MOD;
        return (int)total;
    }
};
// ---- tests ----
long long brute(string s, int t) {
    for (int i = 0; i < t; i++) { string n; for (char c : s) { if (c == 'z') n += "ab"; else n += char(c + 1); } s = n; }
    return s.size() % 1000000007;
}
int main() {
    bool ok = true;
    auto check = [&](string s, int t, long long exp, const char* name) {
        int r = Solution().lengthAfterTransformations(s, t); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check("abcyy", 2, 7, "ex1");
    check("azbk", 1, 5, "ex2");
    mt19937 rng(3335);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6, t = 1 + rng() % 60; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 26);
        check(s, t, brute(s, t), "brute");
    }
    cout << (ok ? "OK 3335" : "FAIL 3335") << "\n";
}
