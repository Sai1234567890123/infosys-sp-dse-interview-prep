// LC 2851 String Transformation
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    typedef array<array<long long,2>,2> Mat;
    Mat mul(const Mat& a, const Mat& b) {
        Mat c{};
        for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++)
            c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
        return c;
    }
public:
    int numberOfWays(string s, string t, long long k) {
        int n = s.size();
        // Every operation is a rotation; the state is just the rotation offset p in [0, n).
        // Count offsets p where rotating s by p gives t: occurrences of t in s+s (start < n), via Z-function.
        string z = t + "#" + s + s.substr(0, n - 1);
        int L = z.size(); vector<int> Z(L, 0);
        for (int i = 1, l = 0, r = 0; i < L; i++) {
            if (i < r) Z[i] = min(r - i, Z[i - l]);
            while (i + Z[i] < L && z[Z[i]] == z[i + Z[i]]) Z[i]++;
            if (i + Z[i] > r) { l = i; r = i + Z[i]; }
        }
        long long good = 0; bool zeroGood = false;               // good offsets; is offset 0 good (s == t)?
        for (int p = 0; p < n; p++) if (Z[n + 1 + p] >= n) { good++; if (p == 0) zeroGood = true; }
        // a = ways to be at offset 0, b = ways to be at one particular non-zero offset.
        // One step: a' = (n-1) b,  b' = a + (n-2) b   (each step moves by any of the n-1 non-zero amounts)
        Mat M{}; M[0][0] = 0; M[0][1] = n - 1; M[1][0] = 1; M[1][1] = n - 2;
        Mat R{}; R[0][0] = R[1][1] = 1;
        for (long long e = k; e > 0; e >>= 1) { if (e & 1) R = mul(R, M); M = mul(M, M); }
        long long a = R[0][0], b = R[1][0];                       // start state (a,b) = (1,0)
        long long ans = (zeroGood ? a : 0) + (good - (zeroGood ? 1 : 0)) % MOD * b;
        return ans % MOD;
    }
};
// ---- tests ----
long long brute(string s, string t, int k) {
    int n = s.size(); map<string, long long> cur; cur[s] = 1;
    for (int step = 0; step < k; step++) {
        map<string, long long> nxt;
        for (auto &[x, w] : cur) for (int l = 1; l < n; l++) nxt[x.substr(n - l) + x.substr(0, n - l)] += w;
        cur = nxt;
    }
    return cur.count(t) ? cur[t] % 1000000007 : 0;
}
int main() {
    bool ok = true;
    ok &= Solution().numberOfWays("abcd", "cdab", 2) == 2;
    ok &= Solution().numberOfWays("ababab", "ababab", 1) == 2;
    mt19937 rng(9);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 5, k = 1 + rng() % 6; string s(n, 'a');
        for (auto &c : s) c = 'a' + rng() % 2;
        int r = rng() % n; string t = s.substr(r) + s.substr(0, r);
        if (rng() % 5 == 0) t[rng() % n] ^= 1;     // sometimes not a rotation
        if (Solution().numberOfWays(s, t, k) != brute(s, t, k)) { ok = false; cout << s << " " << t << " " << k << "\n"; }
    }
    cout << (ok ? "OK 2851" : "FAIL 2851") << "\n";
}
