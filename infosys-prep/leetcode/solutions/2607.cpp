// LC 2607 Make K-Subarray Sums Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long makeSubKSumEqual(vector<int>& arr, int k) {
        int n = arr.size();
        // equal k-sums on a circle <=> arr[i] == arr[(i+k)%n] <=> equal within each class mod gcd(n,k)
        int g = gcd(n, k);
        long long ops = 0;
        for (int s = 0; s < g; s++) {
            vector<int> grp;
            for (int i = s; i < n; i += g) grp.push_back(arr[i]);
            nth_element(grp.begin(), grp.begin() + grp.size() / 2, grp.end());
            int med = grp[grp.size() / 2];          // median minimizes sum of |x - target|
            for (int x : grp) ops += abs((long long)x - med);
        }
        return ops;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int k) {
    int n = a.size(); long long best = LLONG_MAX;
    vector<int> b(n, 1);
    while (true) {
        bool eq = true; long long first = -1;
        for (int s = 0; s < n; s++) { long long sum = 0; for (int t = 0; t < k; t++) sum += b[(s + t) % n]; if (first < 0) first = sum; else if (sum != first) eq = false; }
        if (eq) { long long c = 0; for (int i = 0; i < n; i++) c += abs(a[i] - b[i]); best = min(best, c); }
        int p = 0; while (p < n && b[p] == 4) b[p++] = 1;
        if (p == n) break;
        b[p]++;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,1,3}; ok &= Solution().makeSubKSumEqual(a, 2) == 1; }
    { vector<int> a{2,5,5,7}; ok &= Solution().makeSubKSumEqual(a, 3) == 5; }
    mt19937 rng(7);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % n; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 4;
        auto c = a;
        if (Solution().makeSubKSumEqual(c, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2607" : "FAIL 2607") << "\n";
}
