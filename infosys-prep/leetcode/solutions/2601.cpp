// LC 2601 Prime Subtraction Operation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool primeSubOperation(vector<int>& nums) {
        const int M = 1001;
        vector<bool> isP(M, true); isP[0] = isP[1] = false;
        for (int i = 2; i * i < M; i++)
            if (isP[i]) for (int j = i * i; j < M; j += i) isP[j] = false;
        int prev = 0;                                  // value of the previous element
        for (int x : nums) {
            // make x as small as possible but still > prev: subtract the largest prime p < x - prev
            int best = x;
            for (int p = x - prev - 1; p >= 2; p--)
                if (isP[p]) { best = x - p; break; }
            if (best <= prev) return false;           // even unchanged x is too small
            prev = best;
        }
        return true;
    }
};
// ---- tests ----
bool isPrime(int v) { if (v < 2) return false; for (int d = 2; d * d <= v; d++) if (v % d == 0) return false; return true; }
bool brute(const vector<int>& a, int i, int prev) {
    if (i == (int)a.size()) return true;
    vector<int> opts{a[i]};
    for (int p = 2; p < a[i]; p++) if (isPrime(p)) opts.push_back(a[i] - p);
    for (int v : opts) if (v > prev && brute(a, i + 1, v)) return true;
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{4,9,6,10}; ok &= Solution().primeSubOperation(a) == true; }
    { vector<int> a{6,8,11,12}; ok &= Solution().primeSubOperation(a) == true; }
    { vector<int> a{5,8,3}; ok &= Solution().primeSubOperation(a) == false; }
    if (!ok) { cout << "FAIL 2601 examples\n"; return 0; }
    mt19937 rng(3);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 5; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 20;
        if (Solution().primeSubOperation(a) != brute(a, 0, 0)) { ok = false; break; }
    }
    cout << (ok ? "OK 2601" : "FAIL 2601 brute") << "\n";
}
