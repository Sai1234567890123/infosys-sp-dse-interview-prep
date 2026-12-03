// LC 2712 Minimum Cost to Make All Characters Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(string s) {
        long long n = s.size(), cost = 0;
        for (long long i = 1; i < n; i++)
            if (s[i] != s[i - 1])
                // fix the boundary between i-1 and i: flip prefix [0..i-1] (cost i)
                // or flip suffix [i..n-1] (cost n-i); either flip changes only this boundary
                cost += min(i, n - i);
        return cost;
    }
};
// ---- tests ----
long long brute(const string& s) {                    // Dijkstra over all 2^n strings
    int n = s.size(), start = 0;
    for (int i = 0; i < n; i++) if (s[i] == '1') start |= 1 << i;
    vector<long long> dist(1 << n, LLONG_MAX); dist[start] = 0;
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq; pq.push({0, start});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == 0 || u == (1 << n) - 1) return d;
        for (int i = 0; i < n; i++) {
            int pre = u ^ ((1 << (i + 1)) - 1), suf = u ^ (((1 << n) - 1) ^ ((1 << i) - 1));
            if (d + i + 1 < dist[pre]) { dist[pre] = d + i + 1; pq.push({dist[pre], pre}); }
            if (d + n - i < dist[suf]) { dist[suf] = d + n - i; pq.push({dist[suf], suf}); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumCost("0011") == 2;
    ok &= Solution().minimumCost("010101") == 9;
    mt19937 rng(113);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        if (Solution().minimumCost(s) != brute(s)) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 2712" : "FAIL 2712") << "\n";
}
