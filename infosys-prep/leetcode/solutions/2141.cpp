// LC 2141 Maximum Running Time of N Computers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxRunTime(int n, vector<int>& batteries) {
        // time T is possible iff sum(min(b, T)) >= n * T (a battery helps at most T minutes)
        long long lo = 0, hi = accumulate(batteries.begin(), batteries.end(), 0LL) / n;
        while (lo < hi) {
            long long mid = lo + (hi - lo + 1) / 2;
            long long have = 0;
            for (int b : batteries) have += min<long long>(b, mid);
            if (have >= (long long)n * mid) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
long long brute(int n, vector<int> b) {   // greedy: drop batteries bigger than the average
    sort(b.begin(), b.end()); long long sum = accumulate(b.begin(), b.end(), 0LL);
    while (b.back() > sum / n) { sum -= b.back(); b.pop_back(); n--; }
    return sum / n;
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {3,3,3}, b = {1,1,1,1};
    ok &= s.maxRunTime(2, a) == 4; ok &= s.maxRunTime(2, b) == 2;
    mt19937 rng(15);
    for (int it = 0; it < 500; it++) {
        int m = rng() % 8 + 1, n = rng() % m + 1; vector<int> v(m); for (auto& x : v) x = rng() % 30 + 1;
        if (s.maxRunTime(n, v) != brute(n, v)) ok = false;
    }
    cout << (ok ? "OK 2141" : "FAIL 2141") << endl;
}
