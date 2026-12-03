// LC 3139 Minimum Cost to Equalize Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCostToEqualizeArray(vector<int>& nums, int cost1, int cost2) {
        const long long MOD = 1e9 + 7;
        long long n = nums.size(), mx = *max_element(nums.begin(), nums.end());
        long long mn = *min_element(nums.begin(), nums.end());
        long long sum = accumulate(nums.begin(), nums.end(), 0LL);
        long long best = LLONG_MAX;
        // Try every final value T. Going above 2*max never helps (see note).
        for (long long T = mx; T <= 2 * mx; T++) {
            long long total = n * T - sum;          // increments needed in total
            long long gap = T - mn;                 // increments needed by the smallest element
            long long c;
            if (2LL * cost1 <= cost2) c = total * cost1;              // pairs are never cheaper
            else if (gap <= total - gap)                                // can pair almost everything
                c = (total / 2) * cost2 + (total % 2) * cost1;
            else                                                        // min element needs more than all others
                c = (total - gap) * cost2 + (gap - (total - gap)) * cost1;
            best = min(best, c);
            if (n <= 2 || 2LL * cost1 <= cost2) break;                  // raising T can only cost more
        }
        return (int)(best % MOD);
    }
};
// ---- tests ----
// brute: Dijkstra over sorted states with a value cap
long long brute(vector<int> a, int c1, int c2) {
    int n = a.size(), mx = *max_element(a.begin(), a.end()), cap = 3 * mx + 3;
    sort(a.begin(), a.end());
    map<vector<int>, long long> dist;
    priority_queue<pair<long long, vector<int>>, vector<pair<long long, vector<int>>>, greater<>> pq;
    dist[a] = 0; pq.push({0, a});
    while (!pq.empty()) {
        auto [d, s] = pq.top(); pq.pop();
        if (dist[s] < d) continue;
        if (s.front() == s.back()) return d;
        auto relax = [&](vector<int> t, long long w) {
            sort(t.begin(), t.end());
            if (t.back() > cap) return;
            if (!dist.count(t) || dist[t] > d + w) { dist[t] = d + w; pq.push({d + w, t}); }
        };
        for (int i = 0; i < n; i++) {
            auto t = s; t[i]++; relax(t, c1);
            for (int j = i + 1; j < n; j++) { auto u = s; u[i]++; u[j]++; relax(u, c2); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int, int>> tests = {
        {{4,1}, 5, 2, 15}, {{2,3,3,3,5}, 2, 1, 6}, {{3,5,3}, 1, 3, 4}};
    for (auto& [a, c1, c2, exp] : tests) {
        int got = Solution().minCostToEqualizeArray(a, c1, c2);
        if (got != exp) { ok = false; cout << "FAIL 3139 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3139);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 4 + 1, hi = (n == 4) ? 3 : 6;
        vector<int> a(n); for (auto& x : a) x = rng() % hi + 1;
        int c1 = rng() % 6 + 1, c2 = rng() % 12 + 1;
        long long b = brute(a, c1, c2); int g = Solution().minCostToEqualizeArray(a, c1, c2);
        if (g != b) { ok = false; cout << "FAIL 3139 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3139\n";
}
