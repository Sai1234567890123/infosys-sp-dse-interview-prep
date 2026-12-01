// LC 1711 Count Good Meals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPairs(vector<int>& deliciousness) {
        const int MOD = 1e9 + 7;
        unordered_map<int, int> seen;          // values to the left of the current item
        long long ans = 0;
        for (int x : deliciousness) {
            for (int p = 0; p <= 21; p++) {    // max sum is 2 * 2^20 = 2^21
                auto it = seen.find((1 << p) - x);
                if (it != seen.end()) ans += it->second;
            }
            seen[x]++;
        }
        return ans % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,3,5,7,9}; if (s.countPairs(a) != 4) ok = false; }
    { vector<int> a{1,1,1,3,3,3,7}; if (s.countPairs(a) != 15) ok = false; }
    mt19937 rng(15);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 20;
        if (t % 5 == 0) for (auto &x : a) x = (rng() % 2) << 20;
        long long e = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { int v = a[i] + a[j]; if (v > 0 && (v & (v - 1)) == 0) e++; }
        if (s.countPairs(a) != e) ok = false;
    }
    puts(ok ? "OK 1711" : "FAIL 1711");
}
