// LC 2523 Closest Prime Numbers in Range
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        vector<bool> comp(right + 1, false);            // sieve of Eratosthenes up to right
        comp[0] = true; if (right >= 1) comp[1] = true;
        for (long long i = 2; i * i <= right; i++)
            if (!comp[i]) for (long long j = i * i; j <= right; j += i) comp[j] = true;
        vector<int> ans{-1, -1};
        int prev = -1, best = INT_MAX;
        for (int x = left; x <= right; x++) {
            if (comp[x]) continue;
            if (prev != -1 && x - prev < best) { best = x - prev; ans = {prev, x}; }  // strict < keeps smallest num1
            prev = x;
        }
        return ans;
    }
};
// ---- tests ----
bool isP(int x) { if (x < 2) return false; for (int d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; }
vector<int> brute(int l, int r) {
    vector<int> best{-1, -1}; int bd = INT_MAX;
    for (int a = l; a <= r; a++) if (isP(a)) for (int b = a + 1; b <= r; b++) if (isP(b)) { if (b - a < bd) { bd = b - a; best = {a, b}; } break; }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().closestPrimes(10, 19) == vector<int>{11, 13};
    ok &= Solution().closestPrimes(4, 6) == vector<int>{-1, -1};
    mt19937 rng(2523);
    for (int it = 0; it < 500 && ok; it++) {
        int l = 1 + rng() % 300, r = l + rng() % 100;
        if (Solution().closestPrimes(l, r) != brute(l, r)) ok = false;
    }
    cout << (ok ? "OK 2523" : "FAIL 2523") << endl;
}
