// LC 1573 Number of Ways to Split a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numWays(string s) {
        const long long MOD = 1e9 + 7;
        long long n = s.size();
        vector<int> ones;                        // positions of '1'
        for (int i = 0; i < n; i++) if (s[i] == '1') ones.push_back(i);
        int t = ones.size();
        if (t % 3 != 0) return 0;
        if (t == 0) return (n - 1) * (n - 2) / 2 % MOD;   // choose 2 of the n-1 cut gaps
        int m = t / 3;
        // first cut: anywhere after the m-th one and before the (m+1)-th one
        long long a = ones[m] - ones[m - 1];
        // second cut: after the 2m-th one and before the (2m+1)-th one
        long long b = ones[2 * m] - ones[2 * m - 1];
        return a * b % MOD;
    }
};
// ---- tests ----
long long brute(const string& s) {
    int n = s.size(); long long c = 0;
    for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) {
        int a = count(s.begin(), s.begin() + i, '1'), b = count(s.begin() + i, s.begin() + j, '1'), d = count(s.begin() + j, s.end(), '1');
        if (a == b && b == d) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().numWays("10101") == 4;
    ok &= Solution().numWays("1001") == 0;
    ok &= Solution().numWays("0000") == 3;
    ok &= Solution().numWays(string(100000, '0')) == (int)(99999LL * 99998 / 2 % 1000000007);
    mt19937 rng(3);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 12; string s(n, '0'); for (auto &c : s) if (rng() % 3 == 0) c = '1';
        if (Solution().numWays(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1573" : "FAIL 1573") << "\n";
}
