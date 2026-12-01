// LC 3623 Count Number of Trapezoids I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countTrapezoids(vector<vector<int>>& points) {
        const long long MOD = 1e9 + 7;
        unordered_map<int, long long> rowCnt;          // points per horizontal line y
        for (auto& p : points) rowCnt[p[1]]++;
        long long sum = 0, ans = 0;                    // sum = horizontal segments on earlier lines
        for (auto& [y, k] : rowCnt) {
            long long seg = k * (k - 1) / 2 % MOD;      // ways to pick a horizontal side on this line
            ans = (ans + seg * sum) % MOD;             // pair it with a side on another line
            sum = (sum + seg) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> p, int e) { if (Solution().countTrapezoids(p) != e) ok = false, cout << "FAIL 3623 ex\n"; };
    chk({{1,0},{2,0},{3,0},{2,2},{3,2}}, 3); chk({{0,0},{1,0},{0,1},{2,1}}, 1);
    mt19937 rng(17);
    for (int t = 0; t < 300; t++) {
        set<pair<int,int>> s; int k = rng()%9+4; while ((int)s.size() < k) s.insert({(int)(rng()%4), (int)(rng()%4)});
        vector<vector<int>> p; for (auto& q : s) p.push_back({q.first, q.second});
        int c = 0, m = p.size();
        for (int a = 0; a < m; a++) for (int b = a+1; b < m; b++) for (int d = b+1; d < m; d++) for (int e = d+1; e < m; e++) {
            map<int,int> ys; for (int i : {a,b,d,e}) ys[p[i][1]]++;
            if (ys.size() == 2 && ys.begin()->second == 2) c++;
        }
        if (Solution().countTrapezoids(p) != c) { ok = false; cout << "FAIL 3623 brute\n"; break; }
    }
    if (ok) cout << "OK 3623\n";
}
