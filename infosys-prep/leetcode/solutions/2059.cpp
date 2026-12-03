// LC 2059 Minimum Operations to Convert Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperations(vector<int>& nums, int start, int goal) {
        vector<int> dist(1001, -1);              // only values 0..1000 can be expanded further
        queue<int> q;
        dist[start] = 0; q.push(start);
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int v : nums) {
                long long cand[3] = {(long long)x + v, (long long)x - v, (long long)(x ^ v)};
                for (long long y : cand) {
                    if (y == goal) return dist[x] + 1;         // goal may be outside 0..1000
                    if (y >= 0 && y <= 1000 && dist[y] == -1) { dist[y] = dist[x] + 1; q.push((int)y); }
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<int>& nums, int start, int goal) {
    // Bellman-Ford style relaxation over the in-range states, then one final step to goal.
    const int INF = 1e9; vector<int> d(1001, INF); d[start] = 0;
    for (bool changed = true; changed; ) {
        changed = false;
        for (int x = 0; x <= 1000; x++) if (d[x] < INF)
            for (int v : nums) for (long long y : {(long long)x + v, (long long)x - v, (long long)(x ^ v)})
                if (y >= 0 && y <= 1000 && d[y] > d[x] + 1) { d[y] = d[x] + 1; changed = true; }
    }
    int best = INF;
    for (int x = 0; x <= 1000; x++) if (d[x] < INF)
        for (int v : nums) for (long long y : {(long long)x + v, (long long)x - v, (long long)(x ^ v)})
            if (y == goal) best = min(best, d[x] + 1);
    return best == INF ? -1 : best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> nums, int s, int g, int exp) {
        int got = Solution().minimumOperations(nums, s, g);
        if (got != exp) { ok = false; cout << "FAIL 2059 got " << got << " exp " << exp << "\n"; }
    };
    chk({2,4,12}, 2, 12, 2); chk({3,5,7}, 0, -4, 2); chk({2,8,16}, 0, 1, -1);
    mt19937 rng(29);
    for (int it = 0; it < 200; it++) {
        int n = 1 + rng() % 3; set<int> st;
        while ((int)st.size() < n) { int v = (int)(rng() % 2001) - 1000; if (rng() % 2) v = (int)(rng() % 41) - 20; st.insert(v); }
        vector<int> nums(st.begin(), st.end());
        int s = rng() % 1001, g;
        do { g = (int)(rng() % 3001) - 1000; } while (g == s);
        chk(nums, s, g, brute(nums, s, g));
    }
    cout << (ok ? "OK 2059" : "FAIL 2059") << "\n";
}
