// LC 3609 Minimum Moves to Reach Target in Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long sx, sy;
    const long long INF = LLONG_MAX / 4;
    // walk backwards from (x, y); the previous point is forced except when x == y
    long long back(long long x, long long y) {
        long long steps = 0;
        while (true) {
            if (x == sx && y == sy) return steps;
            if (x < sx || y < sy) return INF;          // coordinates never decrease going forward
            if (x == y) {
                if (x == 0) return INF;                // (0,0) cannot move anywhere
                // last move added m = x to one coordinate that was 0
                long long a = back(0, y), b = back(x, 0);
                long long best = min(a, b);
                return best >= INF ? INF : steps + 1 + best;
            }
            if (x > y) {                               // last move must have increased x
                if (x >= 2 * y) {                      // old x was the max: x = 2 * oldx
                    if (x % 2) return INF;
                    x /= 2;
                } else x -= y;                         // old x < y, so m was y
            } else {
                if (y >= 2 * x) {
                    if (y % 2) return INF;
                    y /= 2;
                } else y -= x;
            }
            steps++;
        }
    }
public:
    int minMoves(int sx, int sy, int tx, int ty) {
        this->sx = sx; this->sy = sy;
        long long r = back(tx, ty);
        return r >= INF ? -1 : (int)r;
    }
};
// ---- tests ----
int brute(int sx, int sy, int tx, int ty) {     // forward BFS, points never exceed the target
    map<pair<int,int>, int> d; queue<pair<int,int>> q; d[{sx, sy}] = 0; q.push({sx, sy});
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        if (x == tx && y == ty) return d[{x, y}];
        int m = max(x, y);
        for (auto nx : {make_pair(x + m, y), make_pair(x, y + m)}) {
            if (nx.first > tx || nx.second > ty || d.count(nx)) continue;
            d[nx] = d[{x, y}] + 1; q.push(nx);
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minMoves(1, 2, 5, 4) == 2;
    ok &= Solution().minMoves(0, 1, 2, 3) == 3;
    ok &= Solution().minMoves(1, 1, 2, 2) == -1;
    if (!ok) { cout << "FAIL 3609 examples\n"; return 0; }
    for (int sx = 0; sx <= 12; sx++) for (int sy = 0; sy <= 12; sy++)
        for (int tx = sx; tx <= 40; tx++) for (int ty = sy; ty <= 40; ty++)
            if (Solution().minMoves(sx, sy, tx, ty) != brute(sx, sy, tx, ty)) {
                cout << "FAIL 3609 brute " << sx << " " << sy << " " << tx << " " << ty << "\n"; return 0; }
    ok &= Solution().minMoves(0, 0, 1000000000, 1000000000) == -1;
    cout << (ok ? "OK 3609\n" : "FAIL 3609 big\n");
}
