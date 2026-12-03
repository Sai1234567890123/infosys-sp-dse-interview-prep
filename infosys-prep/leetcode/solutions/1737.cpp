// LC 1737 Change Minimum Characters to Satisfy One of Three Conditions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCharacters(string a, string b) {
        int n = a.size(), m = b.size();
        vector<int> ca(26, 0), cb(26, 0);
        for (char c : a) ca[c - 'a']++;
        for (char c : b) cb[c - 'a']++;
        int best = INT_MAX;
        // condition 3: both strings become one letter c -> keep the letters equal to c
        for (int c = 0; c < 26; c++) best = min(best, n + m - ca[c] - cb[c]);
        // conditions 1 and 2: pick a split letter c (a..y): one string <= c, the other > c
        int aLE = 0, bLE = 0;                    // prefix counts of letters <= c
        for (int c = 0; c < 25; c++) {
            aLE += ca[c]; bLE += cb[c];
            best = min(best, (n - aLE) + bLE);   // a <= c < b: fix a's big letters and b's small ones
            best = min(best, (m - bLE) + aLE);   // b <= c < a
        }
        return best;
    }
};
// ---- tests ----
// brute: try every possible final pair of strings (tiny lengths)
int brute(const string& a, const string& b) {
    int n = a.size(), m = b.size(), L = n + m, best = INT_MAX;
    vector<int> cur(L, 0);
    long long total = 1; for (int i = 0; i < L; i++) total *= 26;
    for (long long code = 0; code < total; code++) {
        long long t = code;
        for (int i = 0; i < L; i++) { cur[i] = t % 26; t /= 26; }
        int maxA = *max_element(cur.begin(), cur.begin() + n), minA = *min_element(cur.begin(), cur.begin() + n);
        int maxB = *max_element(cur.begin() + n, cur.end()), minB = *min_element(cur.begin() + n, cur.end());
        bool good = maxA < minB || maxB < minA || (minA == maxA && minB == maxB && minA == minB);
        if (!good) continue;
        int ch = 0;
        for (int i = 0; i < n; i++) ch += (a[i] - 'a') != cur[i];
        for (int i = 0; i < m; i++) ch += (b[i] - 'a') != cur[n + i];
        best = min(best, ch);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string a, string b, int want, const char* tag) {
        int r = Solution().minCharacters(a, b);
        if (r != want) { ok = false; cout << "FAIL 1737 " << tag << " " << a << " " << b << " got " << r << " want " << want << "\n"; }
    };
    chk("aba", "caa", 2, "ex1");
    chk("dabadd", "cda", 3, "ex2");
    chk("z", "z", 0, "zz");
    chk("a", "a", 0, "aa");
    mt19937 rng(79);
    const string pool = "aabbczzyyxm";
    for (int it = 0; it < 60 && ok; it++) {
        int n = 1 + rng() % 2, m = 1 + rng() % 2;
        if (it % 3 == 0 && n + m < 4) n++;
        string a(n, 'a'), b(m, 'a');
        for (auto& c : a) c = pool[rng() % pool.size()];
        for (auto& c : b) c = pool[rng() % pool.size()];
        chk(a, b, brute(a, b), "brute");
    }
    cout << (ok ? "OK 1737" : "FAIL 1737") << "\n";
}
