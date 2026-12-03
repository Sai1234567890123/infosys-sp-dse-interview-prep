// LC 1036 Escape a Large Maze
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int N = 1000000;
    // true if from s we reach t, or we visit more cells than any blocked loop could enclose
    bool escapes(const unordered_set<long long>& blocked, vector<int>& s, vector<int>& t, long long limit) {
        unordered_set<long long> seen;
        queue<pair<int, int>> q;
        q.push({s[0], s[1]}); seen.insert((long long)s[0] * N + s[1]);
        int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            if (x == t[0] && y == t[1]) return true;
            if ((long long)seen.size() > limit) return true;   // too big to be enclosed
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || ny < 0 || nx >= N || ny >= N) continue;
                long long key = (long long)nx * N + ny;
                if (blocked.count(key) || seen.count(key)) continue;
                seen.insert(key); q.push({nx, ny});
            }
        }
        return false;                                         // trapped in a small pocket
    }
public:
    bool isEscapePossible(vector<vector<int>>& blocked, vector<int>& source, vector<int>& target) {
        unordered_set<long long> b;
        for (auto& c : blocked) b.insert((long long)c[0] * N + c[1]);
        long long m = blocked.size();
        long long limit = m * (m - 1) / 2;    // most cells m blocks can wall off (a diagonal across a corner)
        // neither point may be trapped (meeting each other also counts as success)
        return escapes(b, source, target, limit) && escapes(b, target, source, limit);
    }
};
// ---- tests ----
bool brute(vector<vector<int>>& blocked, vector<int>& s, vector<int>& t) {   // blocks lie in [0,15]^2, BFS in a 41x41 box
    const int W = 41; vector<vector<char>> bad(W, vector<char>(W, 0)); for (auto &c : blocked) bad[c[0]][c[1]] = 1;
    vector<vector<char>> vis(W, vector<char>(W, 0)); queue<pair<int,int>> q; q.push({s[0], s[1]}); vis[s[0]][s[1]] = 1;
    while (!q.empty()) { auto [x, y] = q.front(); q.pop(); if (x == t[0] && y == t[1]) return true;
        int dx[4] = {1,-1,0,0}, dy[4] = {0,0,1,-1};
        for (int d = 0; d < 4; d++) { int nx = x + dx[d], ny = y + dy[d]; if (nx < 0 || ny < 0 || nx >= W || ny >= W || bad[nx][ny] || vis[nx][ny]) continue; vis[nx][ny] = 1; q.push({nx, ny}); } }
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> b{{0,1},{1,0}}; vector<int> s{0,0}, t{0,2}; ok &= Solution().isEscapePossible(b, s, t) == false; }
    { vector<vector<int>> b{}; vector<int> s{0,0}, t{999999,999999}; ok &= Solution().isEscapePossible(b, s, t) == true; }
    { vector<vector<int>> b{{0,1},{1,0}}; vector<int> s{0,2}, t{0,0}; ok &= Solution().isEscapePossible(b, s, t) == false; }   // target trapped
    { vector<vector<int>> b{{5,4},{5,6},{4,5},{6,5}}; vector<int> s{5,5}, t{100,100}; ok &= Solution().isEscapePossible(b, s, t) == false; }
    if (!ok) { cout << "FAIL 1036 examples\n"; return 0; }
    mt19937 rng(103);
    for (int it = 0; it < 500; it++) {
        set<pair<int,int>> bs; int m = rng() % 60;
        if (rng() % 2) {   // a random diagonal wall plus noise, to create pockets
            int d = 3 + rng() % 12; for (int i = 0; i <= d; i++) bs.insert({i, d - i});
        }
        while ((int)bs.size() < m) bs.insert({(int)(rng() % 16), (int)(rng() % 16)});
        vector<vector<int>> b; for (auto [x, y] : bs) b.push_back({x, y});
        vector<int> s, t;
        do { s = {(int)(rng() % 20), (int)(rng() % 20)}; } while (bs.count({s[0], s[1]}));
        do { t = {(int)(rng() % 20), (int)(rng() % 20)}; } while (bs.count({t[0], t[1]}) || t == s);
        if (Solution().isEscapePossible(b, s, t) != brute(b, s, t)) { cout << "FAIL 1036 brute\n"; return 0; }
    }
    cout << "OK 1036\n";
}
