// LC 2156 Find Substring With Given Hash Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string subStrHash(string s, int power, int modulo, int k, int hashValue) {
        long long M = modulo, p = power % M, pk = 1, h = 0;
        int n = s.size(), ans = 0;
        for (int i = 0; i < k; i++) pk = pk * p % M;            // p^k mod M
        // roll from the right: going left, the new char gets weight p^0 and the rest shift by p
        for (int i = n - 1; i >= 0; i--) {
            h = (h * p + (s[i] - 'a' + 1)) % M;
            if (i + k < n) h = ((h - (s[i + k] - 'a' + 1) * pk) % M + M) % M;   // drop the char leaving the window
            if (i + k <= n && h == hashValue) ans = i;          // keep the leftmost match
        }
        return s.substr(ans, k);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().subStrHash("leetcode", 7, 20, 2, 0) == "ee";
    ok &= Solution().subStrHash("fbxzaad", 31, 100, 3, 32) == "fbx";
    mt19937 rng(2156);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, k = 1 + rng() % n; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 26);
        int p = 1 + rng() % 1000000000, m = 1 + rng() % (rng() % 2 ? 50 : 1000000000);
        int st = rng() % (n - k + 1);
        long long h = 0, pw = 1; for (int j = 0; j < k; j++) { h = (h + (s[st + j] - 'a' + 1) * pw) % m; pw = pw * p % m; }
        string exp;                                              // brute: first window with the same hash
        for (int i = 0; i + k <= n && exp.empty(); i++) { long long g = 0, q = 1; for (int j = 0; j < k; j++) { g = (g + (s[i + j] - 'a' + 1) * q) % m; q = q * p % m; } if (g == h) exp = s.substr(i, k); }
        if (Solution().subStrHash(s, p, m, k, (int)h) != exp) { ok = false; cout << "FAIL 2156 brute\n"; }
    }
    cout << (ok ? "OK 2156" : "FAIL 2156") << "\n";
}
