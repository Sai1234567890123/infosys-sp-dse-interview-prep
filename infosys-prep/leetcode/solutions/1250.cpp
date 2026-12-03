// LC 1250 Check If It Is a Good Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isGoodArray(vector<int>& nums) {
        // Integer combinations of the numbers are exactly the multiples of their gcd (Bezout),
        // so 1 is reachable iff gcd of the whole array is 1.
        int g = 0;
        for (int x : nums) {
            g = __gcd(g, x);
            if (g == 1) return true;
        }
        return g == 1;
    }
};
// ---- tests ----
bool brute(const vector<int>& a) {
    // try integer coefficients in [-B, B] for every element (small arrays only)
    const int B = 15; int n = a.size();
    vector<int> c(n, -B);
    while (true) {
        long long s = 0; for (int i = 0; i < n; i++) s += (long long)c[i] * a[i];
        if (s == 1) return true;
        int i = 0; while (i < n && c[i] == B) { c[i] = -B; i++; }
        if (i == n) return false;
        c[i]++;
    }
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, bool>> tests = {{{12,5,7,23}, true}, {{29,6,10}, true}, {{3,6}, false}, {{1}, true}};
    for (auto& [a, exp] : tests) {
        bool got = Solution().isGoodArray(a);
        if (got != exp) { ok = false; cout << "FAIL 1250 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(1250);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 3 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 12 + 1;
        bool g = Solution().isGoodArray(a), b = brute(a);
        if (g != b) { ok = false; cout << "FAIL 1250 random\n"; }
    }
    if (ok) cout << "OK 1250\n";
}
