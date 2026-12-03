// LC 786 K-th Smallest Prime Fraction
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> kthSmallestPrimeFraction(vector<int>& arr, int k) {
        int n = arr.size();
        double lo = 0, hi = 1;
        // binary search on the value x: count fractions <= x with two pointers
        while (true) {
            double mid = (lo + hi) / 2;
            long long cnt = 0;
            int bestP = 0, bestQ = 1;                 // largest fraction <= mid seen
            int i = -1;
            for (int j = 1; j < n; j++) {             // denominator arr[j]
                // numerators arr[0..i] satisfy arr[i] <= mid * arr[j]; i only grows as j grows
                while (i + 1 < j && arr[i + 1] <= mid * arr[j]) i++;
                cnt += i + 1;
                if (i >= 0 && (long long)arr[i] * bestQ > (long long)bestP * arr[j]) { bestP = arr[i]; bestQ = arr[j]; }
            }
            if (cnt == k) return {bestP, bestQ};      // exactly k fractions <= mid: the largest is the answer
            if (cnt < k) lo = mid; else hi = mid;
        }
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a, int k) {
    vector<pair<int, int>> f;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) f.push_back({a[i], a[j]});
    sort(f.begin(), f.end(), [](auto& x, auto& y) { return (long long)x.first * y.second < (long long)y.first * x.second; });
    return {f[k - 1].first, f[k - 1].second};
}
int main() {
    bool ok = true;
    {
        vector<int> a = {1,2,3,5}; if (Solution().kthSmallestPrimeFraction(a, 3) != vector<int>{2,5}) { ok = false; cout << "FAIL 786 ex1\n"; }
    }
    {
        vector<int> a = {1,7}; if (Solution().kthSmallestPrimeFraction(a, 1) != vector<int>{1,7}) { ok = false; cout << "FAIL 786 ex2\n"; }
    }
    vector<int> primes; for (int p = 2; p < 30000 && primes.size() < 3000; p++) { bool pr = true; for (int d = 2; d * d <= p; d++) if (p % d == 0) { pr = false; break; } if (pr) primes.push_back(p); }
    mt19937 rng(21);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 15 + 2; set<int> st = {1}; while ((int)st.size() < n) st.insert(primes[rng() % (rng() % 2 ? 30 : primes.size())]);
        vector<int> a(st.begin(), st.end()); int k = rng() % (n * (n - 1) / 2) + 1;
        if (Solution().kthSmallestPrimeFraction(a, k) != brute(a, k)) { ok = false; cout << "FAIL 786 brute\n"; }
    }
    if (ok) cout << "OK 786\n";
}
