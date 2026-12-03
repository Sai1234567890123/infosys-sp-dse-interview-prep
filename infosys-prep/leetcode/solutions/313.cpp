// LC 313 Super Ugly Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nthSuperUglyNumber(int n, vector<int>& primes) {
        int k = primes.size();
        vector<long long> ugly(n);
        ugly[0] = 1;
        vector<int> idx(k, 0);   // idx[j]: smallest ugly number not yet multiplied by primes[j]
        for (int i = 1; i < n; i++) {
            long long next = LLONG_MAX;
            for (int j = 0; j < k; j++) next = min(next, ugly[idx[j]] * primes[j]);
            ugly[i] = next;
            // advance every pointer that produced `next`, so duplicates (e.g. 2*7 and 7*2) appear once
            for (int j = 0; j < k; j++)
                if (ugly[idx[j]] * primes[j] == next) idx[j]++;
        }
        return (int)ugly[n - 1];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> p{2,7,13,19}; ok &= Solution().nthSuperUglyNumber(12, p) == 32; }
    { vector<int> p{2,3,5}; ok &= Solution().nthSuperUglyNumber(1, p) == 1; }
    vector<int> allP{2,3,5,7,11,13,17,19,23,29,31};
    mt19937 rng(109);
    for (int it = 0; it < 200 && ok; it++) {
        vector<int> p; for (int q : allP) if (rng() % 3 == 0) p.push_back(q);
        if (p.empty()) p.push_back(allP[rng() % allP.size()]);
        int n = 1 + rng() % 150;
        set<long long> s{1}; long long x = 1; bool fits = true;   // brute: pop the smallest n times
        for (int i = 0; i < n; i++) {
            if (s.empty()) { fits = false; break; }   // n-th value does not fit in int: skip this case
            x = *s.begin(); s.erase(s.begin());
            for (int q : p) if (x * q <= INT_MAX) s.insert(x * q);
        }
        if (!fits) continue;
        if (Solution().nthSuperUglyNumber(n, p) != x) ok = false;
    }
    { vector<int> p; for (int q = 2; (int)p.size() < 100; q++) { bool pr = true; for (int d = 2; d * d <= q; d++) if (q % d == 0) pr = false; if (pr) p.push_back(q); }
      auto t0 = clock(); Solution().nthSuperUglyNumber(100000, p); ok &= (clock() - t0) < 2 * CLOCKS_PER_SEC; }
    cout << (ok ? "OK 313" : "FAIL 313") << "\n";
}
