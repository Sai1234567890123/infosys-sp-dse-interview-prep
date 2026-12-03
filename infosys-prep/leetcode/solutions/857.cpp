// LC 857 Minimum Cost to Hire K Workers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
        int n = quality.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // sort by wage/quality ratio; compare by cross-multiplying to stay exact
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            return (long long)wage[a] * quality[b] < (long long)wage[b] * quality[a];
        });
        priority_queue<int> pq;   // max-heap of the qualities in the current group
        long long sumQ = 0;
        double best = 1e18;
        for (int i : idx) {
            pq.push(quality[i]); sumQ += quality[i];
            if ((int)pq.size() > k) { sumQ -= pq.top(); pq.pop(); }   // drop the most expensive quality
            if ((int)pq.size() == k)                                  // worker i sets the ratio for everyone
                best = min(best, (double)wage[i] / quality[i] * sumQ);
        }
        return best;
    }
};
// ---- tests ----
double brute(const vector<int>& q, const vector<int>& w, int k) {
    int n = q.size(); double best = 1e18;
    for (int m = 0; m < (1 << n); m++) if (__builtin_popcount(m) == k) {
        double r = 0; long long s = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { r = max(r, (double)w[i] / q[i]); s += q[i]; }
        best = min(best, r * s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> q{10,20,5}, w{70,50,30}; ok &= fabs(Solution().mincostToHireWorkers(q, w, 2) - 105.0) < 1e-5; }
    { vector<int> q{3,1,10,10,1}, w{4,8,2,2,7}; ok &= fabs(Solution().mincostToHireWorkers(q, w, 3) - 30.66667) < 1e-5; }
    mt19937 rng(9);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9, k = 1 + rng() % n;
        vector<int> q(n), w(n); for (int i = 0; i < n; i++) { q[i] = 1 + rng() % 30; w[i] = 1 + rng() % 30; }
        double a = Solution().mincostToHireWorkers(q, w, k), b = brute(q, w, k);
        if (fabs(a - b) > 1e-6 * max(1.0, b)) ok = false;
    }
    cout << (ok ? "OK 857" : "FAIL 857") << "\n";
}
