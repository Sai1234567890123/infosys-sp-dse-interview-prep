// LC 3377 Digit Operations to Make Two Integers Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(int n, int m) {
        const int LIM = 10000;
        vector<bool> prime(LIM, true);                 // sieve of Eratosthenes
        prime[0] = prime[1] = false;
        for (int i = 2; i * i < LIM; i++)
            if (prime[i]) for (int j = i * i; j < LIM; j += i) prime[j] = false;
        if (prime[n] || prime[m]) return -1;
        int W = to_string(n).size();
        // Dijkstra where entering a number costs the number itself (cost starts with n)
        vector<long long> dist(LIM, LLONG_MAX);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        dist[n] = n; pq.push({n, n});
        while (!pq.empty()) {
            auto [c, x] = pq.top(); pq.pop();
            if (c > dist[x]) continue;
            if (x == m) return (int)c;
            for (int i = 0, p = 1; i < W; i++, p *= 10) {
                int d = x / p % 10;
                int cand[2] = {-1, -1};
                if (d < 9) cand[0] = x + p;                          // increase this digit
                if (d > 0 && !(W > 1 && i == W - 1 && d == 1)) cand[1] = x - p;  // decrease; leading digit stays >= 1
                for (int y : cand)
                    if (y >= 0 && !prime[y] && c + y < dist[y]) { dist[y] = c + y; pq.push({dist[y], y}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
// brute: same graph built the "string" way (to_string, any digit +-1); a number that loses its
// leading digit can never grow back, so it never reaches m -> must agree with the solution
long long brute(int n, int m) {
    vector<bool> isP(10000, true); isP[0] = isP[1] = false;
    for (int i = 2; i < 10000; i++) if (isP[i]) for (int j = 2 * i; j < 10000; j += i) isP[j] = false;
    if (isP[n] || isP[m]) return -1;
    vector<long long> d(10000, LLONG_MAX); d[n] = n; set<pair<long long,int>> pq{{n, n}};
    while (!pq.empty()) {
        auto [c, x] = *pq.begin(); pq.erase(pq.begin()); if (x == m) return c;
        string s = to_string(x);
        for (size_t i = 0; i < s.size(); i++) for (int dlt : {1, -1}) {
            string t = s; if ((dlt == 1 && t[i] == '9') || (dlt == -1 && t[i] == '0')) continue; t[i] += dlt;
            int y = stoi(t); if (!isP[y] && c + y < d[y]) { pq.erase({d[y], y}); d[y] = c + y; pq.insert({d[y], y}); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minOperations(10, 12) == 85;
    ok &= Solution().minOperations(4, 8) == -1;
    ok &= Solution().minOperations(6, 2) == -1;
    mt19937 rng(131);
    for (int it = 0; it < 300 && ok; it++) {
        int w = 1 + rng() % 4, lo = (w == 1) ? 1 : (int)pow(10, w - 1), hi = (int)pow(10, w) - 1;
        int n = lo + rng() % (hi - lo + 1), m = lo + rng() % (hi - lo + 1);
        if (Solution().minOperations(n, m) != brute(n, m)) { ok = false; cout << "mismatch " << n << " " << m << "\n"; }
    }
    cout << (ok ? "OK 3377" : "FAIL 3377") << "\n";
}
