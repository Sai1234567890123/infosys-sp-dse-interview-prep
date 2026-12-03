// LC 1705 Maximum Number of Eaten Apples
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int eatenApples(vector<int>& apples, vector<int>& days) {
        int n = apples.size(), eaten = 0;
        // min-heap of {rot day, apples left}: always eat the apple that rots soonest
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        for (int d = 0; d < n || !pq.empty(); d++) {
            if (d < n && apples[d] > 0) pq.push({d + days[d], apples[d]});
            while (!pq.empty() && pq.top().first <= d) pq.pop();   // drop rotten batches
            if (pq.empty()) continue;
            auto [rot, cnt] = pq.top(); pq.pop();
            eaten++;                                                // eat one apple today
            if (cnt > 1) pq.push({rot, cnt - 1});
        }
        return eaten;
    }
};
// ---- tests ----
// brute: maximum bipartite matching between days and individual apples (apple of batch i fits day d if i <= d < i + days[i])
int brute(vector<int>& a, vector<int>& dy) {
    int n = a.size(); vector<pair<int,int>> units;
    for (int i = 0; i < n; i++) for (int k = 0; k < a[i]; k++) units.push_back({i, i + dy[i]});
    int D = 0; for (auto& u : units) D = max(D, u.second);
    vector<int> matchUnit(units.size(), -1);
    function<bool(int, vector<char>&)> tryDay = [&](int d, vector<char>& vis) {
        for (int u = 0; u < (int)units.size(); u++) if (!vis[u] && units[u].first <= d && d < units[u].second) {
            vis[u] = 1;
            if (matchUnit[u] < 0 || tryDay(matchUnit[u], vis)) { matchUnit[u] = d; return true; }
        }
        return false;
    };
    int res = 0;
    for (int d = 0; d < D; d++) { vector<char> vis(units.size(), 0); if (tryDay(d, vis)) res++; }
    return res;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> a, vector<int> d, int exp, const char* name) {
        int r = Solution().eatenApples(a, d); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({1,2,3,5,2}, {3,2,1,4,2}, 7, "ex1");
    check({3,0,0,0,0,2}, {3,0,0,0,0,2}, 5, "ex2");
    mt19937 rng(1705);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n), d(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 4; d[i] = a[i] ? 1 + rng() % 5 : 0; }
        check(a, d, brute(a, d), "brute");
    }
    cout << (ok ? "OK 1705" : "FAIL 1705") << "\n";
}
