// LC 1834 Single-Threaded CPU
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        int n = tasks.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return tasks[a][0] < tasks[b][0]; });
        // min-heap of (processing time, index) among available tasks
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        vector<int> res;
        long long t = 0;
        int p = 0;
        while ((int)res.size() < n) {
            if (pq.empty() && t < tasks[idx[p]][0]) t = tasks[idx[p]][0];   // CPU idle: jump ahead
            while (p < n && tasks[idx[p]][0] <= t) { pq.push({tasks[idx[p]][1], idx[p]}); p++; }
            auto [pt, i] = pq.top(); pq.pop();
            t += pt;                                    // run the shortest task to completion
            res.push_back(i);
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>> ts) {
    int n = ts.size(); vector<bool> done(n); vector<int> r; long long t = 0;
    while ((int)r.size() < n) {
        int best = -1;
        for (int i = 0; i < n; i++) if (!done[i] && ts[i][0] <= t && (best < 0 || ts[i][1] < ts[best][1])) best = i;
        if (best < 0) { long long mn = LLONG_MAX; for (int i = 0; i < n; i++) if (!done[i]) mn = min(mn, (long long)ts[i][0]); t = mn; continue; }
        done[best] = true; r.push_back(best); t += ts[best][1];
    }
    return r;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,2},{2,4},{3,2},{4,1}};
    ok &= sol.getOrder(a) == vector<int>({0,2,3,1});
    vector<vector<int>> b = {{7,10},{7,12},{7,5},{7,4},{7,2}};
    ok &= sol.getOrder(b) == vector<int>({4,3,2,0,1});
    mt19937 rng(3);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1; vector<vector<int>> g(n);
        for (auto& v : g) v = {int(rng() % 15 + 1), int(rng() % 6 + 1)};
        if (sol.getOrder(g) != brute(g)) ok = false;
    }
    puts(ok ? "OK 1834" : "FAIL 1834");
}
