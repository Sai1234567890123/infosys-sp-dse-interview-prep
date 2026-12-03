// LC 2056 Number of Valid Move Combinations On Chessboard
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct Move { int r, c, dr, dc, steps; };   // start, direction, number of squares moved
    int n;
    vector<vector<Move>> options;
    vector<Move> chosen;
    // position of a move after t seconds (it stops at its destination)
    static pair<int,int> at(const Move& m, int t) { int s = min(t, m.steps); return {m.r + m.dr * s, m.c + m.dc * s}; }
    static bool clash(const Move& a, const Move& b) {
        for (int t = 1; t <= 7; t++) if (at(a, t) == at(b, t)) return true;   // all moves end by t = 7
        return false;
    }
    int dfs(int i) {
        if (i == n) return 1;
        int total = 0;
        for (auto& m : options[i]) {
            bool okk = true;
            for (int j = 0; j < i && okk; j++) if (clash(m, chosen[j])) okk = false;
            if (!okk) continue;
            chosen[i] = m;
            total += dfs(i + 1);
        }
        return total;
    }
public:
    int countCombinations(vector<string>& pieces, vector<vector<int>>& positions) {
        n = pieces.size();
        options.assign(n, {}); chosen.assign(n, {});
        vector<pair<int,int>> rook{{1,0},{-1,0},{0,1},{0,-1}}, bishop{{1,1},{1,-1},{-1,1},{-1,-1}};
        for (int i = 0; i < n; i++) {
            int r = positions[i][0], c = positions[i][1];
            vector<pair<int,int>> dirs;
            if (pieces[i] != "bishop") dirs.insert(dirs.end(), rook.begin(), rook.end());
            if (pieces[i] != "rook") dirs.insert(dirs.end(), bishop.begin(), bishop.end());
            options[i].push_back({r, c, 0, 0, 0});            // staying put is one choice
            for (auto [dr, dc] : dirs)
                for (int s = 1; r + dr * s >= 1 && r + dr * s <= 8 && c + dc * s >= 1 && c + dc * s <= 8; s++)
                    options[i].push_back({r, c, dr, dc, s});
        }
        return dfs(0);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> p{"rook"}; vector<vector<int>> q{{1,1}}; ok &= Solution().countCombinations(p, q) == 15; }
    { vector<string> p{"queen"}; vector<vector<int>> q{{1,1}}; ok &= Solution().countCombinations(p, q) == 22; }
    { vector<string> p{"bishop"}; vector<vector<int>> q{{4,3}}; ok &= Solution().countCombinations(p, q) == 12; }
    { vector<string> p{"rook","rook"}; vector<vector<int>> q{{1,1},{8,8}}; ok &= Solution().countCombinations(p, q) == 223; }
    { vector<string> p{"queen","bishop"}; vector<vector<int>> q{{5,7},{3,4}}; ok &= Solution().countCombinations(p, q) == 281; }
    cout << (ok ? "OK 2056" : "FAIL 2056") << "\n";
}
