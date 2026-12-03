// LC 964 Least Operators to Express Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int leastOpsExpressTarget(int x, int target) {
        // Write target in base x. One copy of x^k costs k operators (k-1 '*' plus a '+'/'-'),
        // except x^0 = x/x which costs 2. Subtract 1 at the end: the first term has no sign.
        // pos = cost to build the low digits exactly; neg = cost to build (x^k - low digits),
        // i.e. overshoot by one unit of the current power and subtract.
        long long pos = 0, neg = 0;
        int k = 0;
        for (long long t = target; t > 0; t /= x, k++) {
            long long d = t % x;
            if (k == 0) {
                pos = d * 2;
                neg = (x - d) * 2;
            } else {
                long long p2 = min(d * k + pos, (d + 1) * k + neg);         // use d copies, or d+1 copies minus the borrow
                long long n2 = min((x - d) * k + pos, (x - d - 1) * k + neg);
                pos = p2; neg = n2;
            }
        }
        // finally either stop, or take one more x^k and subtract the borrowed part
        return (int)min(pos, k + neg) - 1;
    }
};
// ---- tests ----
// brute: shortest path over values, each step adds or subtracts one term x^e
int brute(int x, int target) {
    int B = 2 * x * target + x;
    vector<int> terms, costs;
    for (long long p = 1, e = 0; p <= B; p *= x, e++) { terms.push_back(p); costs.push_back(e == 0 ? 2 : e); }
    vector<int> dist(2 * B + 1, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[B] = 0; pq.push({0, 0});
    while (!pq.empty()) {
        auto [dd, v] = pq.top(); pq.pop();
        if (dd > dist[v + B]) continue;
        if (v == target) return dd - 1;
        for (size_t i = 0; i < terms.size(); i++) for (int s : {1, -1}) {
            int w = v + s * terms[i];
            if (w < -B || w > B) continue;
            if (dd + costs[i] < dist[w + B]) { dist[w + B] = dd + costs[i]; pq.push({dist[w + B], w}); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    vector<tuple<int, int, int>> tests = {{3, 19, 5}, {5, 501, 8}, {100, 100000000, 3}};
    for (auto& [x, t, exp] : tests) {
        int got = Solution().leastOpsExpressTarget(x, t);
        if (got != exp) { ok = false; cout << "FAIL 964 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(964);
    for (int t = 0; t < 300 && ok; t++) {
        int x = rng() % 6 + 2, tg = rng() % 300 + 1;
        int g = Solution().leastOpsExpressTarget(x, tg), b = brute(x, tg);
        if (g != b) { ok = false; cout << "FAIL 964 random x=" << x << " t=" << tg << " got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 964\n";
}
