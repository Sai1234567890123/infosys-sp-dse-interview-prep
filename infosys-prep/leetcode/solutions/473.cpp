// LC 473 Matchsticks to Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool makesquare(vector<int>& matchsticks) {
        int n = matchsticks.size();
        long long total = accumulate(matchsticks.begin(), matchsticks.end(), 0LL);   // up to 1.5e9: keep it 64-bit
        if (total % 4) return false;
        long long side = total / 4;
        for (int x : matchsticks) if (x > side) return false;
        // fill[mask] = length already placed on the current (unfinished) side using sticks in mask, -1 if impossible
        vector<long long> fill(1 << n, -1);
        fill[0] = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (fill[mask] < 0) continue;
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) continue;
                if (fill[mask] + matchsticks[i] <= side)          // stick fits on the current side
                    fill[mask | 1 << i] = (fill[mask] + matchsticks[i]) % side;   // full side -> start a new one
            }
        }
        return fill[(1 << n) - 1] == 0;
    }
};
// ---- tests ----
bool brute(const vector<int>& m) {                  // try all 4^n assignments of sticks to sides
    int n = m.size(), total = 1; for (int i = 0; i < n; i++) total *= 4;
    for (int code = 0; code < total; code++) {
        long long s[4] = {0, 0, 0, 0}; int c = code;
        for (int i = 0; i < n; i++) { s[c % 4] += m[i]; c /= 4; }
        if (s[0] == s[1] && s[1] == s[2] && s[2] == s[3]) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> m{1,1,2,2,2}; ok &= Solution().makesquare(m) == true; }
    { vector<int> m{3,3,3,3,4}; ok &= Solution().makesquare(m) == false; }
    if (!ok) { cout << "FAIL 473 examples\n"; return 0; }
    mt19937 rng(53);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 8; vector<int> m(n); for (auto& x : m) x = 1 + rng() % 4;
        if (Solution().makesquare(m) != brute(m)) { cout << "FAIL 473 brute\n"; return 0; }
    }
    { vector<int> m(15, 100000000); m.pop_back(); m.pop_back(); m.pop_back(); ok &= Solution().makesquare(m) == true; }   // large lengths
    cout << (ok ? "OK 473\n" : "FAIL 473 big\n");
}
