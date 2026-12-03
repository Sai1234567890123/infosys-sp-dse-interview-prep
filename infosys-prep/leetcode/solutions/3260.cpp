// LC 3260 Find the Largest Palindrome Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestPalindrome(int n, int k) {
        vector<int> pw(n);                               // pw[i] = 10^i mod k
        pw[0] = 1 % k;
        for (int i = 1; i < n; i++) pw[i] = pw[i - 1] * 10 % k;
        int h = (n + 1) / 2;                             // digit pairs (outermost first); middle digit alone if n odd
        vector<int> w(h);                                // value mod k added per unit of the digit in pair p
        for (int p = 0; p < h; p++) w[p] = (p == n - 1 - p) ? pw[p] : (pw[p] + pw[n - 1 - p]) % k;
        // can[p][r] = pairs p..h-1 can contribute a total of r (mod k)
        vector<vector<char>> can(h + 1, vector<char>(k, 0));
        can[h][0] = 1;
        for (int p = h - 1; p >= 0; p--)
            for (int r = 0; r < k; r++)
                for (int d = 0; d <= 9 && !can[p][r]; d++)
                    if (can[p + 1][((r - d * w[p]) % k + k) % k]) can[p][r] = 1;
        // greedy from the most significant pair: biggest digit that still allows remainder 0 overall
        string s(n, '0');
        int need = 0;
        for (int p = 0; p < h; p++) {
            for (int d = 9; d >= (p == 0 ? 1 : 0); d--) {
                int rest = ((need - d * w[p]) % k + k) % k;
                if (can[p + 1][rest]) { s[p] = s[n - 1 - p] = '0' + d; need = rest; break; }
            }
        }
        return s;
    }
};
// ---- tests ----
string brute(int n, int k) {
    long long lo = 1; for (int i = 1; i < n; i++) lo *= 10; long long hi = lo * 10 - 1; if (n == 1) lo = 1;
    for (long long x = hi; x >= lo; x--) { string s = to_string(x); string r(s.rbegin(), s.rend()); if (s == r && x % k == 0) return s; }
    return "";
}
int main() {
    bool ok = true;
    ok &= Solution().largestPalindrome(3, 5) == "595";
    ok &= Solution().largestPalindrome(1, 4) == "8";
    ok &= Solution().largestPalindrome(5, 6) == "89898";
    for (int n = 1; n <= 7 && ok; n++) for (int k = 1; k <= 9 && ok; k++) if (Solution().largestPalindrome(n, k) != brute(n, k)) { ok = false; cout << n << " " << k << "\n"; }
    { string s = Solution().largestPalindrome(100000, 7); int r = 0; for (char c : s) r = (r * 10 + c - '0') % 7; ok &= r == 0 && s.size() == 100000 && s[0] != '0'; }
    cout << (ok ? "OK 3260" : "FAIL 3260") << "\n";
}
