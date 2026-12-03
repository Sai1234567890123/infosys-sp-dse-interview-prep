// LC 1960 Maximum Product of the Length of Two Palindromic Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxProduct(string s) {
        int n = s.size();
        // Manacher (odd): d[c] = number of radii, palindrome s[c-d+1 .. c+d-1] has length 2d-1
        vector<int> d(n);
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 1 : min(d[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            d[i] = k;
            if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
        }
        // pre[i] = longest odd palindrome ending at or before i
        vector<int> pre(n, 1), suf(n, 1);
        for (int c = 0; c < n; c++) pre[c + d[c] - 1] = max(pre[c + d[c] - 1], 2 * d[c] - 1);
        for (int i = n - 2; i >= 0; i--) pre[i] = max(pre[i], pre[i + 1] - 2);   // shrink: ending one earlier loses 2
        for (int i = 1; i < n; i++) pre[i] = max(pre[i], pre[i - 1]);           // "at or before"
        // suf[i] = longest odd palindrome starting at or after i (mirror of pre)
        for (int c = 0; c < n; c++) suf[c - d[c] + 1] = max(suf[c - d[c] + 1], 2 * d[c] - 1);
        for (int i = 1; i < n; i++) suf[i] = max(suf[i], suf[i - 1] - 2);
        for (int i = n - 2; i >= 0; i--) suf[i] = max(suf[i], suf[i + 1]);
        long long best = 0;
        for (int i = 0; i + 1 < n; i++) best = max(best, (long long)pre[i] * suf[i + 1]);   // split between i and i+1
        return best;
    }
};
// ---- tests ----
long long brute(string& s) {
    int n = s.size(); vector<int> pre(n, 0), suf(n, 0);
    auto pal = [&](int i, int j) { while (i < j) if (s[i++] != s[j--]) return false; return true; };
    for (int i = 0; i < n; i++) for (int j = i; j < n; j += 2) if (pal(i, j)) { int L = j - i + 1; for (int e = j; e < n; e++) pre[e] = max(pre[e], L); for (int b = 0; b <= i; b++) suf[b] = max(suf[b], L); }
    long long r = 0; for (int i = 0; i + 1 < n; i++) r = max(r, (long long)pre[i] * suf[i + 1]); return r;
}
int main() {
    bool ok = true;
    ok &= Solution().maxProduct("ababbb") == 9;
    ok &= Solution().maxProduct("zaaaxbbby") == 9;
    if (!ok) cout << "FAIL 1960 examples\n";
    mt19937 rng(1960);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 14; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (Solution().maxProduct(s) != brute(s)) { ok = false; cout << "FAIL 1960 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 1960" : "FAIL 1960") << "\n";
}
