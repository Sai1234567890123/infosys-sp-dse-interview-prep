// LC 43 Multiply Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string multiply(string num1, string num2) {
        int n = num1.size(), m = num2.size();
        vector<int> d(n + m, 0);              // d[i+j+1] collects digit products, like school multiplication
        for (int i = n - 1; i >= 0; i--)
            for (int j = m - 1; j >= 0; j--) {
                int p = (num1[i] - '0') * (num2[j] - '0') + d[i + j + 1];
                d[i + j + 1] = p % 10;
                d[i + j] += p / 10;           // carry goes one place to the left
            }
        string res;
        for (int x : d) if (!(res.empty() && x == 0)) res += char('0' + x); // skip leading zeros
        return res.empty() ? "0" : res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().multiply("2", "3") != "6") { ok = false; cout << "FAIL 43 ex1\n"; }
    if (Solution().multiply("123", "456") != "56088") { ok = false; cout << "FAIL 43 ex2\n"; }
    mt19937_64 rng(11);
    for (int t = 0; t < 500; t++) {
        unsigned long long a = rng() % 1000000000ULL, b = rng() % 1000000000ULL;
        if (t % 10 == 0) a = 0;
        if (Solution().multiply(to_string(a), to_string(b)) != to_string(a * b)) { ok = false; cout << "FAIL 43 brute\n"; break; }
    }
    if (ok) cout << "OK 43\n";
}
