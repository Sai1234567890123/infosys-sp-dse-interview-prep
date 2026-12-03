// LC 3518 Smallest Palindromic Rearrangement II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long CAP;
    // C(n, r) but capped at CAP (we only ever need to compare with k)
    long long binomCapped(int n, int r) {
        r = min(r, n - r);
        long long res = 1;
        for (int i = 0; i < r; i++) {
            res = res * (n - i) / (i + 1);       // exact: res is C(n, i+1) here
            if (res >= CAP) return CAP;          // C(n, i) only grows up to i = n/2
        }
        return res;
    }
    // number of distinct arrangements of the multiset cnt, capped at CAP
    long long perms(const array<int, 26>& cnt) {
        int n = 0; for (int x : cnt) n += x;
        long long res = 1;
        for (int c = 0; c < 26 && res < CAP; c++) {
            res = min(CAP, res * binomCapped(n, cnt[c]));   // choose slots for letter c
            n -= cnt[c];
        }
        return res;
    }
public:
    string smallestPalindrome(string s, int k) {
        CAP = (long long)k + 1;
        array<int, 26> half{}; for (char c : s) half[c - 'a']++;
        string mid = "";
        for (int c = 0; c < 26; c++) { if (half[c] % 2) mid = string(1, 'a' + c); half[c] /= 2; }
        if (perms(half) < k) return "";          // fewer than k palindromes
        int m = s.size() / 2;
        string left;
        long long kk = k;
        for (int pos = 0; pos < m; pos++) {
            for (int c = 0; c < 26; c++) if (half[c]) {
                half[c]--;
                long long p = perms(half);       // palindromes whose left half starts with left + c
                if (kk <= p) { left += char('a' + c); break; }
                kk -= p; half[c]++;              // skip all of them
            }
        }
        string right = left; reverse(right.begin(), right.end());
        return left + mid + right;
    }
};
// ---- tests ----
string brute(string s, int k) {
    sort(s.begin(), s.end()); int c = 0;
    do { string r = s; reverse(r.begin(), r.end()); if (r == s && ++c == k) return s; } while (next_permutation(s.begin(), s.end()));
    return "";
}
int main() {
    bool ok = true;
    if (Solution().smallestPalindrome("abba", 2) != "baab") { ok = false; cout << "FAIL 3518 ex1\n"; }
    if (Solution().smallestPalindrome("aa", 2) != "") { ok = false; cout << "FAIL 3518 ex2\n"; }
    if (Solution().smallestPalindrome("bacab", 1) != "abcba") { ok = false; cout << "FAIL 3518 ex3\n"; }
    mt19937 rng(9);
    for (int t = 0; t < 400 && ok; t++) {
        int h = rng() % 5; string L; for (int i = 0; i < h; i++) L += char('a' + rng() % 3);
        string R = L; reverse(R.begin(), R.end()); string s = L + (rng() % 2 ? string(1, 'a' + rng() % 3) : "") + R;
        if (s.empty()) s = "a";
        int k = rng() % 15 + 1;
        if (Solution().smallestPalindrome(s, k) != brute(s, k)) { ok = false; cout << "FAIL 3518 brute " << s << " " << k << "\n"; }
    }
    { string big; for (int i = 0; i < 10000; i++) big += char('a' + (i < 5000 ? i % 26 : (9999 - i) % 26)); Solution().smallestPalindrome(big, 1000000); }
    if (ok) cout << "OK 3518\n";
}
