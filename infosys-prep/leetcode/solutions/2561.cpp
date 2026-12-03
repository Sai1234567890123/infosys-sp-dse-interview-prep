// LC 2561 Rearranging Fruits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(vector<int>& basket1, vector<int>& basket2) {
        map<int, int> bal;                            // count in basket1 minus count in basket2
        int mn = INT_MAX;
        for (int x : basket1) { bal[x]++; mn = min(mn, x); }
        for (int x : basket2) { bal[x]--; mn = min(mn, x); }
        vector<int> extra;                            // fruits that must change basket
        for (auto& [v, c] : bal) {
            if (c % 2) return -1;                     // odd total count can never be split evenly
            for (int t = 0; t < abs(c) / 2; t++) extra.push_back(v);
        }
        // extra is sorted (map order); half of it leaves basket1, half leaves basket2.
        // pair the cheapest half with the most expensive half; each swap costs
        // min(cheaper fruit, 2 * global min) - the second option swaps twice via the cheapest fruit
        long long cost = 0;
        for (size_t i = 0; i < extra.size() / 2; i++) cost += min(extra[i], 2 * mn);
        return cost;
    }
};
// ---- tests ----
long long brute(vector<int> a, vector<int> b) {      // Dijkstra over states (baskets kept sorted)
    int n = a.size();
    sort(a.begin(), a.end()); sort(b.begin(), b.end());
    map<pair<vector<int>,vector<int>>, long long> dist;
    priority_queue<pair<long long, pair<vector<int>,vector<int>>>, vector<pair<long long, pair<vector<int>,vector<int>>>>, greater<>> pq;
    dist[{a, b}] = 0; pq.push({0, {a, b}});
    while (!pq.empty()) {
        auto [d, st] = pq.top(); pq.pop();
        if (dist[st] < d) continue;
        if (st.first == st.second) return d;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            auto x = st.first, y = st.second; long long c = min(x[i], y[j]); swap(x[i], y[j]);
            sort(x.begin(), x.end()); sort(y.begin(), y.end());
            auto key = make_pair(x, y);
            if (!dist.count(key) || dist[key] > d + c) { dist[key] = d + c; pq.push({d + c, key}); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{4,2,2,2}, b{1,4,1,2}; ok &= Solution().minCost(a, b) == 1; }
    { vector<int> a{2,3,4,1}, b{3,2,5,1}; ok &= Solution().minCost(a, b) == -1; }
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> a(n), b(n);
        for (auto& x : a) x = 1 + rng() % 6;
        for (auto& x : b) x = 1 + rng() % 6;
        if (Solution().minCost(a, b) != brute(a, b)) { ok = false; cout << "mismatch\n"; }
    }
    // force solvable cases: shuffle a doubled multiset into two baskets
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> v; for (int i = 0; i < n; i++) { int x = 1 + rng() % 8; v.push_back(x); v.push_back(x); }
        shuffle(v.begin(), v.end(), rng); vector<int> a(v.begin(), v.begin() + n), b(v.begin() + n, v.end());
        if (Solution().minCost(a, b) != brute(a, b)) { ok = false; cout << "mismatch2\n"; }
    }
    cout << (ok ? "OK 2561" : "FAIL 2561") << "\n";
}
