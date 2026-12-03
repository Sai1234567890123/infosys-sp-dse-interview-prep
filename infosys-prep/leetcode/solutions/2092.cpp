// LC 2092 Find All People With Secret
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    vector<int> findAllPeople(int n, vector<vector<int>>& meetings, int firstPerson) {
        par.resize(n);
        iota(par.begin(), par.end(), 0);
        par[find(firstPerson)] = find(0);                  // person 0's group = people who know
        sort(meetings.begin(), meetings.end(), [](auto& a, auto& b) { return a[2] < b[2]; });
        int m = meetings.size();
        for (int i = 0; i < m; ) {
            int j = i;
            while (j < m && meetings[j][2] == meetings[i][2]) j++;
            // union everyone meeting at this time (secret spreads instantly within the time)
            for (int k = i; k < j; k++) {
                int a = find(meetings[k][0]), b = find(meetings[k][1]);
                if (a != b) par[a] = b;
            }
            // anyone not linked to person 0 did not learn it: undo their links
            for (int k = i; k < j; k++)
                for (int p : {meetings[k][0], meetings[k][1]})
                    if (find(p) != find(0)) par[p] = p;
            i = j;
        }
        vector<int> ans;
        for (int p = 0; p < n; p++) if (find(p) == find(0)) ans.push_back(p);
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>> m, int fp) {
    vector<int> know(n, 0); know[0] = know[fp] = 1;
    set<int> times; for (auto& x : m) times.insert(x[2]);
    for (int t : times) {
        bool ch = true;
        while (ch) { ch = false;
            for (auto& x : m) if (x[2] == t && know[x[0]] != know[x[1]]) { know[x[0]] = know[x[1]] = 1; ch = true; } }
    }
    vector<int> r; for (int i = 0; i < n; i++) if (know[i]) r.push_back(i); return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> m{{1,2,5},{2,3,8},{1,5,10}}; ok &= Solution().findAllPeople(6, m, 1) == vector<int>{0,1,2,3,5}; }
    { vector<vector<int>> m{{3,1,3},{1,2,2},{0,3,3}}; ok &= Solution().findAllPeople(4, m, 3) == vector<int>{0,1,3}; }
    { vector<vector<int>> m{{3,4,2},{1,2,1},{2,3,1}}; ok &= Solution().findAllPeople(5, m, 1) == vector<int>{0,1,2,3,4}; }
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 8, k = 1 + rng() % 12, fp = 1 + rng() % (n - 1);
        vector<vector<int>> m;
        for (int i = 0; i < k; i++) { int x = rng() % n, y; do y = rng() % n; while (y == x); m.push_back({x, y, 1 + (int)(rng() % 4)}); }
        auto exp = brute(n, m, fp);
        if (Solution().findAllPeople(n, m, fp) != exp) ok = false;
    }
    cout << (ok ? "OK 2092" : "FAIL 2092") << "\n";
}
