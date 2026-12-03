// LC 3317 Find the Number of Possible Ways for an Event
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfWays(int n, int x, int y) {
        const long long MOD = 1e9 + 7;
        int m = min(n, x);
        // S[j] = Stirling number of 2nd kind S(i, j): split i performers into j non-empty unlabeled groups
        vector<long long> S(m + 1, 0);
        S[0] = 1;
        for (int i = 1; i <= n; i++)
            for (int j = min(i, m); j >= 0; j--)
                S[j] = j ? (S[j - 1] + j * S[j]) % MOD : 0;   // new person: own group, or join one of j
        long long ans = 0, perm = 1, ypow = 1;              // perm = x!/(x-j)!, ypow = y^j
        for (int j = 1; j <= m; j++) {
            perm = perm * (x - j + 1) % MOD;                // assign the j groups to distinct stages
            ypow = ypow * y % MOD;                          // score each non-empty band
            ans = (ans + S[j] * perm % MOD * ypow) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(int n, int x, int y) {   // enumerate stage assignments, count y^(#non-empty stages)
    long long total = 0; vector<int> a(n, 0);
    while (true) {
        set<int> st(a.begin(), a.end()); long long p = 1; for (size_t i = 0; i < st.size(); i++) p *= y; total += p;
        int i = 0; while (i < n && a[i] == x - 1) a[i++] = 0; if (i == n) break; a[i]++;
    }
    return total % 1000000007;
}
int main() {
    bool ok = true; Solution s;
    ok &= s.numberOfWays(1, 2, 3) == 6; ok &= s.numberOfWays(5, 2, 1) == 32; ok &= s.numberOfWays(3, 3, 4) == 684;
    for (int n = 1; n <= 5; n++) for (int x = 1; x <= 4; x++) for (int y = 1; y <= 3; y++) ok &= s.numberOfWays(n, x, y) == brute(n, x, y);
    ok &= s.numberOfWays(1000, 1000, 1000) >= 0;
    cout << (ok ? "OK 3317" : "FAIL 3317") << endl;
}
