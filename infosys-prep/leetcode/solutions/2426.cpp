// LC 2426 Number of Pairs Satisfying Inequality
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        // rewrite: a[i] <= a[j] + diff where a[x] = nums1[x] - nums2[x]
        const int OFF = 30001, SZ = 60005;      // a in [-2e4, 2e4], a+diff in [-3e4, 3e4]
        vector<int> bit(SZ + 1, 0);
        auto add = [&](int v) { for (int i = v + OFF; i <= SZ; i += i & -i) bit[i]++; };
        auto countLE = [&](int v) { long long c = 0; for (int i = v + OFF; i > 0; i -= i & -i) c += bit[i]; return c; };
        long long ans = 0;
        for (int j = 0; j < (int)nums1.size(); j++) {
            int a = nums1[j] - nums2[j];
            ans += countLE(a + diff);           // earlier i with a[i] <= a[j] + diff
            add(a);
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, vector<int>& b, int d) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) c += a[i] - a[j] <= b[i] - b[j] + d;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,5}, b{2,2,1}; ok &= Solution().numberOfPairs(a, b, 1) == 3; }
    { vector<int> a{3,-1}, b{-2,2}; ok &= Solution().numberOfPairs(a, b, -1) == 0; }
    if (!ok) cout << "FAIL 2426 examples\n";
    mt19937 rng(2426);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = (int)(rng() % 20001) - 10000; b[i] = (int)(rng() % 20001) - 10000; }
        if (it % 2) for (int i = 0; i < n; i++) { a[i] %= 5; b[i] %= 5; }
        int d = (int)(rng() % 20001) - 10000; if (it % 3 == 0) d = (int)(rng() % 7) - 3;
        if (Solution().numberOfPairs(a, b, d) != brute(a, b, d)) { ok = false; cout << "FAIL 2426 brute\n"; }
    }
    cout << (ok ? "OK 2426" : "FAIL 2426") << "\n";
}
