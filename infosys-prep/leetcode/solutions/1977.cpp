// LC 1977 Number of Ways to Separate Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfCombinations(string num) {
        const int MOD = 1e9 + 7;
        int n = num.size();
        // lcp[a][b] = length of the common prefix of num[a..] and num[b..] (fits in short, n <= 3500)
        vector<vector<short>> lcp(n + 1, vector<short>(n + 1, 0));
        for (int a = n - 1; a >= 0; a--)
            for (int b = n - 1; b > a; b--)
                if (num[a] == num[b]) lcp[a][b] = lcp[a + 1][b + 1] + 1;
        // S[e][L] = number of splits of num[0..e) whose last number has length <= L (prefix sums over L).
        // Before row e is processed it holds raw counts f (last number exactly length L).
        vector<vector<int>> S(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i <= n; i++) {
            if (i > 0) for (int L = 1; L <= n; L++) S[i][L] = (S[i][L] + S[i][L - 1]) % MOD;  // raw -> prefix
            if (i == n || num[i] == '0') continue;     // a number cannot start with 0
            for (int L = 1; i + L <= n; L++) {         // next number = num[i..i+L)
                long long ways;
                if (i == 0) ways = 1;
                else {
                    ways = S[i][min(L - 1, i)];        // any shorter previous number is smaller
                    if (L <= i) {                      // previous number of the same length: compare digits
                        int a = i - L, c = lcp[a][i];
                        if (c >= L || num[a + c] < num[i + c]) ways += S[i][L] - S[i][L - 1];
                    }
                }
                S[i + L][L] = (S[i + L][L] + ways % MOD + MOD) % MOD;
            }
        }
        return S[n][n];
    }
};
// ---- tests ----
long long brute(const string& s) {
    int n = s.size(); long long c = 0;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        vector<string> parts; string cur;
        for (int i = 0; i < n; i++) { cur += s[i]; if (i == n - 1 || (mask >> i & 1)) { parts.push_back(cur); cur = ""; } }
        bool g = true;
        for (size_t i = 0; i < parts.size(); i++) {
            if (parts[i][0] == '0') g = false;
            if (i && stoll(parts[i - 1]) > stoll(parts[i])) g = false;
        }
        c += g;
    }
    return c;
}
int main() {
    bool ok = true;
    if (Solution().numberOfCombinations("327") != 2) { ok = false; cout << "FAIL 1977 ex1\n"; }
    if (Solution().numberOfCombinations("094") != 0) { ok = false; cout << "FAIL 1977 ex2\n"; }
    if (Solution().numberOfCombinations("0") != 0) { ok = false; cout << "FAIL 1977 ex3\n"; }
    mt19937 rng(24);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 12 + 1; string s;
        for (int i = 0; i < n; i++) s += char('0' + (rng() % 4 == 0 ? 0 : rng() % 3 + 1));
        if (brute(s) != Solution().numberOfCombinations(s)) { ok = false; cout << "FAIL 1977 brute " << s << "\n"; }
    }
    string big(3500, '1');
    auto t0 = clock(); Solution().numberOfCombinations(big);
    if (ok) cout << "OK 1977 (n=3500 in " << (clock() - t0) * 1000 / CLOCKS_PER_SEC << " ms)\n";
}
