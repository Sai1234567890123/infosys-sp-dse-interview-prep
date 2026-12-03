// LC 3001 Minimum Moves to Capture The Queen
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // is square (px, py) strictly between (x1, y1) and (x2, y2) on the straight line joining them?
    bool between(int x1, int y1, int x2, int y2, int px, int py) {
        int dx = (x2 > x1) - (x2 < x1), dy = (y2 > y1) - (y2 < y1);   // unit step toward the target
        for (int x = x1 + dx, y = y1 + dy; x != x2 || y != y2; x += dx, y += dy)
            if (x == px && y == py) return true;
        return false;
    }
public:
    int minMovesToCaptureTheQueen(int a, int b, int c, int d, int e, int f) {
        // rook (a,b) shares a row or column with the queen and the bishop does not block
        if ((a == e || b == f) && !between(a, b, e, f, c, d)) return 1;
        // bishop (c,d) shares a diagonal with the queen and the rook does not block
        if (abs(c - e) == abs(d - f) && !between(c, d, e, f, a, b)) return 1;
        // otherwise 2 always works: the rook reaches the queen's row or column, or the blocking
        // bishop steps aside, then the other piece captures
        return 2;
    }
};
// ---- tests ----
// brute: real move generation, search 1 and 2 moves deep
struct St { int r[2], bi[2], q[2]; };
vector<St> moves(const St &s, bool &capture) {
    vector<St> out; capture = false;
    int dirsR[4][2] = {{1,0},{-1,0},{0,1},{0,-1}}, dirsB[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
    for (int piece = 0; piece < 2; piece++) {
        auto &dirs = piece == 0 ? dirsR : dirsB;
        int px = piece == 0 ? s.r[0] : s.bi[0], py = piece == 0 ? s.r[1] : s.bi[1];
        int ox = piece == 0 ? s.bi[0] : s.r[0], oy = piece == 0 ? s.bi[1] : s.r[1];
        for (auto &dd : dirs) for (int x = px + dd[0], y = py + dd[1]; x >= 1 && x <= 8 && y >= 1 && y <= 8; x += dd[0], y += dd[1]) {
            if (x == ox && y == oy) break;                      // own piece blocks
            if (x == s.q[0] && y == s.q[1]) { capture = true; break; }
            St t = s; if (piece == 0) { t.r[0] = x; t.r[1] = y; } else { t.bi[0] = x; t.bi[1] = y; }
            out.push_back(t);
        }
    }
    return out;
}
int brute(int a, int b, int c, int d, int e, int f) {
    St s{{a, b}, {c, d}, {e, f}}; bool cap;
    auto nx = moves(s, cap); if (cap) return 1;
    for (auto &t : nx) { bool c2; moves(t, c2); if (c2) return 2; }
    return 3;
}
int main() {
    bool ok = true;
    ok &= Solution().minMovesToCaptureTheQueen(1, 1, 8, 8, 2, 3) == 2;
    ok &= Solution().minMovesToCaptureTheQueen(5, 3, 3, 4, 5, 2) == 1;
    mt19937 rng(3001);
    for (int it = 0; it < 20000 && ok; it++) {
        int v[6]; for (int &x : v) x = 1 + rng() % 8;
        set<pair<int,int>> sq{{v[0], v[1]}, {v[2], v[3]}, {v[4], v[5]}};
        if (sq.size() < 3) continue;                            // pieces on distinct squares
        if (Solution().minMovesToCaptureTheQueen(v[0], v[1], v[2], v[3], v[4], v[5]) != brute(v[0], v[1], v[2], v[3], v[4], v[5])) {
            ok = false; cout << "FAIL 3001 brute\n";
        }
    }
    cout << (ok ? "OK 3001" : "FAIL 3001") << "\n";
}
