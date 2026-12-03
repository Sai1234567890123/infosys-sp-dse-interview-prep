// LC 3519 Count Numbers with Non-Decreasing Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int MOD = 1e9 + 7;
    // convert a decimal string to its base-b digits (most significant first)
    vector<int> toBase(string s, int b) {
        vector<int> num; for (char c : s) num.push_back(c - '0');
        vector<int> res;
        while (!(num.size() == 1 && num[0] == 0)) {
            vector<int> q; int rem = 0;
            for (int d : num) {                   // long division of num by b
                rem = rem * 10 + d;
                if (!q.empty() || rem / b) q.push_back(rem / b);
                rem %= b;
            }
            res.push_back(rem);
            num = q.empty() ? vector<int>{0} : q;
        }
        if (res.empty()) res.push_back(0);
        reverse(res.begin(), res.end());
        return res;
    }
    // count numbers in [0, X] with non-decreasing base-b digits
    // (leading zeros are harmless: 0 <= any digit, so they never break the order)
    long long countUpTo(const vector<int>& X, int b) {
        // ways[d] = number of "free" prefixes (already < X) whose last digit is d
        vector<long long> ways(b, 0);
        int tightLast = 0; bool tightAlive = true;
        for (int x : X) {
            vector<long long> nw(b, 0);
            for (int last = 0; last < b; last++) if (ways[last])
                for (int d = last; d < b; d++) nw[d] = (nw[d] + ways[last]) % MOD;   // free prefixes extend with any d >= last
            if (tightAlive) {
                for (int d = tightLast; d < x; d++) nw[d] = (nw[d] + 1) % MOD;          // drop below X here
                if (x >= tightLast) tightLast = x; else tightAlive = false;             // stay equal to X
            }
            ways = nw;
        }
        long long total = tightAlive ? 1 : 0;   // X itself
        for (auto w : ways) total = (total + w) % MOD;
        return total;
    }
    bool good(const vector<int>& X) { for (size_t i = 1; i < X.size(); i++) if (X[i] < X[i - 1]) return false; return true; }
public:
    int countNumbers(string l, string r, int b) {
        vector<int> L = toBase(l, b), R = toBase(r, b);
        long long ans = countUpTo(R, b) - countUpTo(L, b) + (good(L) ? 1 : 0);   // [l, r] = [0, r] - [0, l] + l
        return (int)(((ans % MOD) + MOD) % MOD);
    }
};
// ---- tests ----
int brute(long long l, long long r, int b) {
    int c = 0;
    for (long long x = l; x <= r; x++) {
        vector<int> d; long long y = x; while (y) { d.push_back(y % b); y /= b; }
        bool ok = true; for (size_t i = 1; i < d.size(); i++) if (d[i] > d[i - 1]) ok = false;   // d is reversed
        c += ok;
    }
    return c;
}
int main() {
    bool ok = true;
    if (Solution().countNumbers("23", "28", 8) != 3) { ok = false; cout << "FAIL 3519 ex1\n"; }
    if (Solution().countNumbers("2", "7", 2) != 2) { ok = false; cout << "FAIL 3519 ex2\n"; }
    mt19937 rng(5);
    for (int t = 0; t < 400 && ok; t++) {
        long long a = rng() % 3000 + 1, c = rng() % 3000 + 1; if (a > c) swap(a, c); int b = rng() % 9 + 2;
        int got = Solution().countNumbers(to_string(a), to_string(c), b), exp = brute(a, c, b);
        if (got != exp) { ok = false; cout << "FAIL 3519 brute " << a << " " << c << " " << b << " " << got << " " << exp << "\n"; }
    }
    // big input should run fast
    string big(100, '9'); Solution().countNumbers("1", big, 2);
    if (ok) cout << "OK 3519\n";
}
