// LC 3075 Maximize Happiness of Selected Children
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumHappinessSum(vector<int>& happiness, int k) {
        sort(happiness.rbegin(), happiness.rend());   // take the largest first
        long long sum = 0;
        for (int i = 0; i < k; i++) {
            int v = happiness[i] - i;                  // it has dropped by i before being picked
            if (v <= 0) break;                         // the rest would add 0
            sum += v;
        }
        return sum;
    }
};
// ---- tests ----
long long brute(vector<int> a, int k) {
    int n = a.size(); vector<int> p(n); iota(p.begin(), p.end(), 0); long long best = 0;
    do { long long s = 0; for (int i = 0; i < k; i++) s += max(0, a[p[i]] - i); best = max(best, s); }
    while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().maximumHappinessSum(a, 2) == 4; }
    { vector<int> a{1,1,1,1}; ok &= Solution().maximumHappinessSum(a, 2) == 1; }
    { vector<int> a{2,3,4,5}; ok &= Solution().maximumHappinessSum(a, 1) == 5; }
    mt19937 rng(3075);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6, k = 1 + rng() % n; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 6;
        vector<int> b = a;
        if (Solution().maximumHappinessSum(a, k) != brute(b, k)) ok = false;
    }
    cout << (ok ? "OK 3075" : "FAIL 3075") << endl;
}
