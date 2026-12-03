// LC 564 Find the Closest Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string nearestPalindromic(string n) {
        int len = n.size();
        long long num = stoll(n);
        set<long long> cand;
        cand.insert((long long)pow(10, len - 1) - 1);   // 99..9 with one digit fewer (e.g. 100 -> 99)
        cand.insert((long long)pow(10, len) + 1);       // 10..01 with one digit more (e.g. 99 -> 101)
        long long prefix = stoll(n.substr(0, (len + 1) / 2));
        for (long long p : {prefix - 1, prefix, prefix + 1}) {
            // mirror the left half (with the middle digit once when len is odd)
            string a = to_string(p), b = a;
            if ((int)a.size() != (len + 1) / 2) continue;   // length changed: covered by the 99..9 / 10..01 cases
            if (len % 2) b.pop_back();
            reverse(b.begin(), b.end());
            cand.insert(stoll(a + b));
        }
        cand.erase(num);                                // the number itself does not count
        long long best = -1;
        for (long long c : cand) {
            if (c < 0) continue;
            if (best == -1 || llabs(c - num) < llabs(best - num) ||
                (llabs(c - num) == llabs(best - num) && c < best)) best = c;   // tie -> smaller
        }
        return to_string(best);
    }
};
// ---- tests ----
bool isPal(long long v) { string s = to_string(v); return s == string(s.rbegin(), s.rend()); }
long long brute(long long n) {
    for (long long d = 1;; d++) { if (n - d >= 0 && isPal(n - d)) return n - d; if (isPal(n + d)) return n + d; }
}
int main() {
    bool ok = true;
    if (Solution().nearestPalindromic("123") != "121") { ok = false; cout << "FAIL 564 ex1\n"; }
    if (Solution().nearestPalindromic("1") != "0") { ok = false; cout << "FAIL 564 ex2\n"; }
    if (Solution().nearestPalindromic("999999999999999999") != "1000000000000000001") { ok = false; cout << "FAIL 564 big\n"; }
    for (long long v = 1; v <= 20000 && ok; v++)
        if (Solution().nearestPalindromic(to_string(v)) != to_string(brute(v))) { ok = false; cout << "FAIL 564 brute " << v << "\n"; }
    mt19937_64 rng(24);
    for (int t = 0; t < 300 && ok; t++) {
        long long v = rng() % 100000000 + 1;
        if (Solution().nearestPalindromic(to_string(v)) != to_string(brute(v))) { ok = false; cout << "FAIL 564 brute " << v << "\n"; }
    }
    if (ok) cout << "OK 564\n";
}
