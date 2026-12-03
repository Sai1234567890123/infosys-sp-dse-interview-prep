// LC 909 Snakes and Ladders
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size(), last = n * n;
        // label -> board value, following the zigzag numbering from the bottom-left
        auto cell = [&](int label) {
            int idx = label - 1, rowFromBottom = idx / n, col = idx % n;
            if (rowFromBottom % 2 == 1) col = n - 1 - col;      // odd rows run right-to-left
            return board[n - 1 - rowFromBottom][col];
        };
        vector<int> dist(last + 1, -1);
        queue<int> q;
        q.push(1); dist[1] = 0;
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            if (cur == last) return dist[cur];
            for (int nxt = cur + 1; nxt <= min(cur + 6, last); nxt++) {
                int dest = cell(nxt) == -1 ? nxt : cell(nxt);   // take snake/ladder once
                if (dist[dest] == -1) { dist[dest] = dist[cur] + 1; q.push(dest); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& b) {
    // Bellman-Ford style relaxation over squares, using explicit coordinates
    int n = b.size(), last = n * n;
    vector<int> val(last + 1);
    int label = 1;
    for (int r = n - 1, k = 0; r >= 0; r--, k++) {
        if (k % 2 == 0) for (int c = 0; c < n; c++) val[label++] = b[r][c];
        else for (int c = n - 1; c >= 0; c--) val[label++] = b[r][c];
    }
    const int INF = 1e9; vector<int> d(last + 1, INF); d[1] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (int s = 1; s <= last; s++) if (d[s] < INF && s != last)
            for (int t = s + 1; t <= min(s + 6, last); t++) {
                int dst = val[t] == -1 ? t : val[t];
                if (d[s] + 1 < d[dst]) { d[dst] = d[s] + 1; ch = true; }
            }
    }
    return d[last] >= INF ? -1 : d[last];
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> b = {{-1,-1,-1,-1,-1,-1},{-1,-1,-1,-1,-1,-1},{-1,-1,-1,-1,-1,-1},{-1,35,-1,-1,13,-1},{-1,-1,-1,-1,-1,-1},{-1,15,-1,-1,-1,-1}};
        int got = Solution().snakesAndLadders(b);
        if (got != 4) { ok = false; cout << "FAIL 909 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> b = {{-1,-1},{-1,3}};
        int got = Solution().snakesAndLadders(b);
        if (got != 1) { ok = false; cout << "FAIL 909 ex2 got " << got << "\n"; }
    }
    mt19937 rng(909);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 4 + 2; vector<vector<int>> b(n, vector<int>(n, -1));
        for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) if (rng() % 3 == 0) b[r][c] = rng() % (n * n) + 1;
        b[n - 1][0] = -1;                                   // square 1
        if (n % 2 == 1) b[0][n - 1] = -1; else b[0][0] = -1; // square n^2
        int g = Solution().snakesAndLadders(b), e = brute(b);
        if (g != e) { ok = false; cout << "FAIL 909 random got " << g << " exp " << e << "\n"; }
    }
    if (ok) cout << "OK 909\n";
}
