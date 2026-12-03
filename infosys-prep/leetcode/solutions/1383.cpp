// LC 1383 Maximum Performance of a Team
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxPerformance(int n, vector<int>& speed, vector<int>& efficiency, int k) {
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return efficiency[a] > efficiency[b]; });
        priority_queue<int, vector<int>, greater<int>> pq;   // speeds of the current team
        long long sum = 0, best = 0;
        for (int i : idx) {                // efficiency[i] = minimum of the team built so far
            pq.push(speed[i]); sum += speed[i];
            if ((int)pq.size() > k) { sum -= pq.top(); pq.pop(); }   // keep the k fastest
            best = max(best, sum * efficiency[i]);   // compare exact values, take mod only at the end
        }
        return (int)(best % 1000000007);
    }
};
// ---- tests ----
long long brute(int n, vector<int>& sp, vector<int>& ef, int k) {
    long long best = 0;
    for (int m = 1; m < (1 << n); m++) if (__builtin_popcount(m) <= k) {
        long long s = 0; int mn = INT_MAX;
        for (int i = 0; i < n; i++) if (m >> i & 1) { s += sp[i]; mn = min(mn, ef[i]); }
        best = max(best, s * mn); }
    return best % 1000000007;
}
int main() {
    bool ok = true;
    vector<int> sp = {2,10,3,1,5,8}, ef = {5,4,3,9,7,2};
    int exp[] = {60, 68, 72};
    for (int k = 2; k <= 4; k++) { Solution s; if (s.maxPerformance(6, sp, ef, k) != exp[k-2]) { ok = false; cout << "FAIL 1383 example k=" << k << "\n"; } }
    mt19937 rng(1383);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 100000 + 1; b[i] = rng() % 100000000 + 1; }
        Solution s; if (s.maxPerformance(n, a, b, k) != brute(n, a, b, k)) { ok = false; cout << "FAIL 1383 brute\n"; }
    }
    if (ok) cout << "OK 1383\n";
}
