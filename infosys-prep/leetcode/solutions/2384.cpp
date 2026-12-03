// LC 2384 Largest Palindromic Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestPalindromic(string num) {
        int cnt[10] = {0};
        for (char c : num) cnt[c - '0']++;
        string half;
        for (int d = 9; d >= 0; d--) {
            if (d == 0 && half.empty()) break;      // pairs of 0 alone would be leading zeros
            half += string(cnt[d] / 2, '0' + d);   // biggest digits on the outside
            cnt[d] %= 2;
        }
        string mid;
        for (int d = 9; d >= 0; d--) if (cnt[d] > 0) { mid = string(1, '0' + d); break; }   // largest leftover
        string rev(half.rbegin(), half.rend());
        return half + mid + rev;   // never empty: if half is empty some digit is left for mid
    }
};
// ---- tests ----
bool better(const string& a, const string& b) { return a.size() != b.size() ? a.size() > b.size() : a > b; }
string brute(string num) {   // every palindrome up to length n, keep the largest buildable one
    int cnt[10] = {0}; for (char c : num) cnt[c - '0']++;
    string best = "";
    for (int L = 1; L <= (int)num.size(); L++) {
        int h = (L + 1) / 2, lim = 1; for (int i = 0; i < h; i++) lim *= 10;
        for (int v = 0; v < lim; v++) {
            string a = to_string(v); a = string(h - a.size(), '0') + a;
            string p = a + string(a.rbegin() + (L % 2), a.rend());
            if (p.size() > 1 && p[0] == '0') continue;
            int c2[10] = {0}; bool okk = true; for (char c : p) if (++c2[c - '0'] > cnt[c - '0']) okk = false;
            if (okk && (best.empty() || better(p, best))) best = p;
        }
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, string exp) { string r = Solution().largestPalindromic(s); if (r != exp) { ok = false; printf("FAIL 2384 %s got %s exp %s\n", s.c_str(), r.c_str(), exp.c_str()); } };
    chk("444947137", "7449447"); chk("00009", "9"); chk("00", "0");
    mt19937 rng(21);
    for (int t = 0; t < 300; t++) { int n = rng() % 7 + 1; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 4); chk(s, brute(s)); }
    if (ok) puts("OK 2384");
}
