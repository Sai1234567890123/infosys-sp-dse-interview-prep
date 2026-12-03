// LC 1847 Closest Room
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> closestRoom(vector<vector<int>>& rooms, vector<vector<int>>& queries) {
        int k = queries.size();
        // process queries from largest minSize to smallest; a room becomes usable once its size >= minSize
        sort(rooms.begin(), rooms.end(), [](auto& a, auto& b) { return a[1] > b[1]; });
        vector<int> order(k);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return queries[a][1] > queries[b][1]; });
        set<int> ids;                                   // ids of rooms with size >= current minSize
        vector<int> ans(k, -1);
        size_t r = 0;
        for (int qi : order) {
            int pref = queries[qi][0], need = queries[qi][1];
            while (r < rooms.size() && rooms[r][1] >= need) ids.insert(rooms[r++][0]);
            auto it = ids.lower_bound(pref);            // smallest id >= pref
            int best = -1;
            if (it != ids.end()) best = *it;
            if (it != ids.begin()) {
                int lo = *prev(it);                     // largest id < pref
                if (best == -1 || pref - lo <= best - pref) best = lo;   // tie -> smaller id
            }
            ans[qi] = best;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>>& rooms, vector<vector<int>>& qs) {
    vector<int> res;
    for (auto& q : qs) {
        int best = -1;
        for (auto& r : rooms) if (r[1] >= q[1]) {
            if (best == -1 || abs(r[0] - q[0]) < abs(best - q[0]) || (abs(r[0] - q[0]) == abs(best - q[0]) && r[0] < best)) best = r[0];
        }
        res.push_back(best);
    }
    return res;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> rooms, vector<vector<int>> q, vector<int> exp, const char* name) {
        vector<int> r = Solution().closestRoom(rooms, q); if (r != exp) { ok = false; cout << name << " failed\n"; }
    };
    check({{2,2},{1,2},{3,2}}, {{3,1},{3,3},{5,2}}, {3,-1,3}, "ex1");
    check({{1,4},{2,3},{3,5},{4,1},{5,2}}, {{2,3},{2,4},{2,5}}, {2,1,3}, "ex2");
    mt19937 rng(1847);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, k = 1 + rng() % 8;
        vector<int> idpool(20); iota(idpool.begin(), idpool.end(), 1); shuffle(idpool.begin(), idpool.end(), rng);
        vector<vector<int>> rooms(n), q(k);
        for (int i = 0; i < n; i++) rooms[i] = {idpool[i], 1 + (int)(rng() % 6)};
        for (auto& x : q) x = {1 + (int)(rng() % 22), 1 + (int)(rng() % 7)};
        auto rc = rooms;
        check(rooms, q, brute(rc, q), "brute");
    }
    cout << (ok ? "OK 1847" : "FAIL 1847") << "\n";
}
