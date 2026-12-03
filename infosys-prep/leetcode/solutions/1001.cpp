// LC 1001 Grid Illumination
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> gridIllumination(int n, vector<vector<int>>& lamps, vector<vector<int>>& queries) {
        // count of lit lamps on each row, column, diagonal (r-c) and anti-diagonal (r+c)
        unordered_map<long long, int> row, col, dg, adg;
        set<pair<int, int>> on;                          // distinct lamps that are on
        for (auto& l : lamps) {
            int r = l[0], c = l[1];
            if (!on.insert({r, c}).second) continue;     // duplicate lamp listed twice
            row[r]++; col[c]++; dg[(long long)r - c]++; adg[(long long)r + c]++;
        }
        vector<int> ans;
        for (auto& q : queries) {
            int r = q[0], c = q[1];
            bool lit = row[r] > 0 || col[c] > 0 || dg[(long long)r - c] > 0 || adg[(long long)r + c] > 0;
            ans.push_back(lit ? 1 : 0);
            for (int dr = -1; dr <= 1; dr++)             // turn off the 3x3 block around the query
                for (int dc = -1; dc <= 1; dc++) {
                    int rr = r + dr, cc = c + dc;
                    if (on.erase({rr, cc})) {
                        row[rr]--; col[cc]--; dg[(long long)rr - cc]--; adg[(long long)rr + cc]--;
                    }
                }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& L, vector<vector<int>>& Q) {
    set<pair<int,int>> on; for (auto& l : L) on.insert({l[0], l[1]}); vector<int> a;
    for (auto& q : Q) { int r = q[0], c = q[1], lit = 0; for (auto& p : on) if (p.first == r || p.second == c || p.first - p.second == r - c || p.first + p.second == r + c) lit = 1; a.push_back(lit);
        for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) on.erase({r + dr, c + dc}); }
    return a;
}
int main() {
    bool ok = true;
    { vector<vector<int>> l{{0,0},{4,4}}, q{{1,1},{1,0}}; ok &= Solution().gridIllumination(5,l,q) == vector<int>{1,0}; }
    { vector<vector<int>> l{{0,0},{4,4}}, q{{1,1},{1,1}}; ok &= Solution().gridIllumination(5,l,q) == vector<int>{1,1}; }
    { vector<vector<int>> l{{0,0},{0,4}}, q{{0,4},{0,1},{1,4}}; ok &= Solution().gridIllumination(5,l,q) == vector<int>{1,1,0}; }
    mt19937 rng(10);
    for (int t = 0; t < 300 && ok; t++) {
        int n = 1 + rng() % 6, a = rng() % 6, b = rng() % 6; vector<vector<int>> l(a), q(b);
        for (auto& v : l) v = {(int)(rng() % n), (int)(rng() % n)};
        for (auto& v : q) v = {(int)(rng() % n), (int)(rng() % n)};
        ok &= Solution().gridIllumination(n,l,q) == brute(n,l,q);
    }
    puts(ok ? "OK 1001" : "FAIL 1001");
}
