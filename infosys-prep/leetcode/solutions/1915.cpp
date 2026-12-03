// LC 1915 Number of Wonderful Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long wonderfulSubstrings(string word) {
        // mask bit b = parity of letter b in the prefix; a substring's parities = XOR of two prefix masks
        vector<long long> cnt(1 << 10, 0);
        cnt[0] = 1;                                  // empty prefix
        int mask = 0;
        long long ans = 0;
        for (char ch : word) {
            mask ^= 1 << (ch - 'a');
            ans += cnt[mask];                        // all letters even: same mask earlier
            for (int b = 0; b < 10; b++)
                ans += cnt[mask ^ (1 << b)];         // exactly letter b odd: masks differ in bit b
            cnt[mask]++;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const string& w) {
    long long c = 0;
    for (size_t l = 0; l < w.size(); l++) { int f[10] = {0}; for (size_t r = l; r < w.size(); r++) { f[w[r] - 'a']++; int odd = 0; for (int x : f) odd += x % 2; c += odd <= 1; } }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().wonderfulSubstrings("aba") == 4;
    ok &= Solution().wonderfulSubstrings("aabb") == 9;
    ok &= Solution().wonderfulSubstrings("he") == 2;
    mt19937 rng(137);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 30, K = 1 + rng() % 10; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % K;
        if (Solution().wonderfulSubstrings(s) != brute(s)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1915" : "FAIL 1915") << "\n";
}
