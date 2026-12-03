// LC 1654 Minimum Jumps to Reach Home
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumJumps(vector<int>& forbidden, int a, int b, int x) {
        const int LIM = 6000;   // max(forbidden) + a + b: going further right never helps
        // seen[pos][back]: back = 1 if we arrived here with a backward jump
        vector<array<bool, 2>> seen(LIM + 1, {false, false});
        for (int f : forbidden) seen[f][0] = seen[f][1] = true;   // forbidden cells act as visited
        queue<pair<int, int>> q;
        q.push({0, 0});
        seen[0][0] = true;
        for (int steps = 0; !q.empty(); steps++) {   // level-by-level BFS = fewest jumps
            for (int sz = q.size(); sz > 0; sz--) {
                auto [p, back] = q.front(); q.pop();
                if (p == x) return steps;
                int f = p + a;                                     // forward jump always allowed
                if (f <= LIM && !seen[f][0]) { seen[f][0] = true; q.push({f, 0}); }
                int bk = p - b;                                    // backward only if last jump was forward
                if (!back && bk >= 0 && !seen[bk][1]) { seen[bk][1] = true; q.push({bk, 1}); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<int> forbidden, int a, int b, int x) {   // same BFS with a much larger bound
    const int LIM = 40000;
    set<int> fb(forbidden.begin(), forbidden.end());
    vector<array<int, 2>> dist(LIM + 1, {-1, -1});
    queue<pair<int, int>> q; q.push({0, 0}); dist[0][0] = 0;
    while (!q.empty()) {
        auto [p, back] = q.front(); q.pop();
        if (p == x) return dist[p][back];
        int f = p + a;
        if (f <= LIM && !fb.count(f) && dist[f][0] < 0) { dist[f][0] = dist[p][back] + 1; q.push({f, 0}); }
        int bk = p - b;
        if (!back && bk >= 0 && !fb.count(bk) && dist[bk][1] < 0) { dist[bk][1] = dist[p][back] + 1; q.push({bk, 1}); }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> f{14,4,18,1,15}; ok &= Solution().minimumJumps(f, 3, 15, 9) == 3; }
    { vector<int> f{8,3,16,6,12,20}; ok &= Solution().minimumJumps(f, 15, 13, 11) == -1; }
    { vector<int> f{1,6,2,14,5,17,4}; ok &= Solution().minimumJumps(f, 16, 9, 7) == 2; }
    mt19937 rng(7);
    for (int it = 0; it < 300 && ok; it++) {
        bool big = it % 2;
        int R = big ? 2000 : 40;
        int a = 1 + rng() % R, b = 1 + rng() % R, x = rng() % (R + 1);
        int cnt = 1 + rng() % (big ? 1000 : 15);
        set<int> fs;
        while ((int)fs.size() < cnt) { int v = 1 + rng() % R; if (v != x) fs.insert(v); }
        vector<int> f(fs.begin(), fs.end());
        int r1 = Solution().minimumJumps(f, a, b, x), r2 = brute(f, a, b, x);
        if (r1 != r2) { ok = false; cout << "mismatch a=" << a << " b=" << b << " x=" << x << " " << r1 << " " << r2 << "\n"; }
    }
    cout << (ok ? "OK 1654" : "FAIL 1654") << "\n";
}
