// LC 3086 Minimum Moves to Pick K Ones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumMoves(vector<int>& nums, int k, int maxChanges) {
        int n = nums.size();
        // c = longest run of ones, capped at 3: standing in the middle of "111" gives
        // one free pick (cost 0) and two neighbours (cost 1 each)
        int c = 0, run = 0;
        for (int v : nums) { run = v ? run + 1 : 0; c = max(c, min(run, 3)); }
        c = min(c, k);
        // a created one costs 2 moves (create next to Alice, swap in); a real one at distance d costs d
        if (k - c <= maxChanges) return max(c - 1, 0) + 2LL * (k - c);
        // otherwise use every change, and pick need = k - maxChanges real ones that are closest together:
        // a window of consecutive ones with Alice at its median
        vector<long long> pos, pre{0};
        for (int i = 0; i < n; i++) if (nums[i]) { pos.push_back(i); pre.push_back(pre.back() + i); }
        int need = k - maxChanges, m = pos.size();
        long long best = LLONG_MAX;
        for (int l = 0; l + need <= m; l++) {
            int r = l + need - 1, mid = l + need / 2;
            long long left = pos[mid] * (mid - l) - (pre[mid] - pre[l]);            // ones left of the median
            long long right = (pre[r + 1] - pre[mid + 1]) - pos[mid] * (r - mid);    // ones right of the median
            best = min(best, left + right);
        }
        return best + 2LL * maxChanges;
    }
};
// ---- tests ----
// brute: BFS over (array mask, changes used, picked) for every starting index
long long brute(vector<int> nums, int k, int maxChanges) {
    int n = nums.size(); long long best = LLONG_MAX;
    for (int a = 0; a < n; a++) {
        int mask = 0; for (int i = 0; i < n; i++) if (nums[i]) mask |= 1 << i;
        int picked = 0; if (mask >> a & 1) { picked = 1; mask &= ~(1 << a); }
        map<tuple<int,int,int>, int> dist; queue<tuple<int,int,int>> q;
        dist[{mask, 0, picked}] = 0; q.push({mask, 0, picked});
        while (!q.empty()) {
            auto [ms, ch, pk] = q.front(); q.pop(); int d = dist[{ms, ch, pk}];
            if (pk == k) { best = min(best, (long long)d); break; }
            vector<tuple<int,int,int>> nxt;
            if (ch < maxChanges) for (int j = 0; j < n; j++) if (j != a && !(ms >> j & 1)) nxt.push_back({ms | 1 << j, ch + 1, pk});
            for (int x = 0; x < n; x++) for (int y : {x - 1, x + 1}) if (y >= 0 && y < n && (ms >> x & 1) && !(ms >> y & 1)) {
                int nm = (ms & ~(1 << x)) | (1 << y), np = pk;
                if (y == a) { nm &= ~(1 << y); np++; }
                nxt.push_back({nm, ch, np});
            }
            for (auto& s : nxt) if (!dist.count(s)) { dist[s] = d + 1; q.push(s); }
        }
    }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> v, int k, int mc, long long exp, const char* name) {
        long long r = Solution().minimumMoves(v, k, mc); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({1,1,0,0,0,1,1,0,0,1}, 3, 1, 3, "ex1");
    check({0,0,0,0}, 2, 3, 4, "ex2");
    mt19937 rng(3086);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 6; vector<int> v(n); int s = 0; for (auto& x : v) { x = rng() % 2; s += x; }
        int mc = rng() % 4, k = 1 + rng() % max(1, min(5, s + mc));
        if (s + mc < k) continue;
        check(v, k, mc, brute(v, k, mc), "brute");
    }
    cout << (ok ? "OK 3086" : "FAIL 3086") << "\n";
}
