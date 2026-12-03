// LC 466 Count The Repetitions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getMaxRepetitions(string s1, int n1, string s2, int n2) {
        int L = s2.size();
        // For every position p in s2: scanning one full copy of s1 starting while waiting for s2[p],
        // how many whole s2 copies get finished (cnt[p]) and where we end up (nxt[p]).
        vector<int> cnt(L, 0), nxt(L, 0);
        for (int p = 0; p < L; p++) {
            int q = p, c = 0;
            for (char ch : s1)
                if (ch == s2[q]) { q++; if (q == L) { q = 0; c++; } }   // greedy matching is optimal for subsequences
            cnt[p] = c; nxt[p] = q;
        }
        long long total = 0; int p = 0;
        for (int i = 0; i < n1; i++) { total += cnt[p]; p = nxt[p]; }   // one jump per copy of s1
        return (int)(total / n2);                    // each str2 needs n2 copies of s2
    }
};
// ---- tests ----
bool isSub(const string& small, const string& big) {
    size_t i = 0; for (char c : big) if (i < small.size() && small[i] == c) i++;
    return i == small.size();
}
int brute(string s1, int n1, string s2, int n2) {
    string a; for (int i = 0; i < n1; i++) a += s1;
    int m = 0;
    while (true) {
        string b; for (int i = 0; i < n2 * (m + 1); i++) b += s2;
        if (b.size() > a.size() || !isSub(b, a)) break;
        m++;
    }
    return m;
}
int main() {
    bool ok = true;
    auto chk = [&](string s1, int n1, string s2, int n2, int exp) { int r = Solution().getMaxRepetitions(s1, n1, s2, n2); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk("acb", 4, "ab", 2, 2);
    chk("acb", 1, "acb", 1, 1);
    mt19937 rng(13);
    for (int it = 0; it < 400 && ok; it++) {
        int a = 1 + rng() % 5, b = 1 + rng() % 4, n1 = 1 + rng() % 8, n2 = 1 + rng() % 3; string s1, s2;
        for (int i = 0; i < a; i++) s1 += char('a' + rng() % 3);
        for (int i = 0; i < b; i++) s2 += char('a' + rng() % 3);
        chk(s1, n1, s2, n2, brute(s1, n1, s2, n2));
    }
    cout << (ok ? "OK 466" : "FAIL 466") << "\n";
}
