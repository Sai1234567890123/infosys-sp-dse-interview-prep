// LC 2101 Detonate the Maximum Bombs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumDetonation(vector<vector<int>>& bombs) {
        int n = bombs.size();
        vector<vector<int>> adj(n);                   // directed edge i -> j if j is inside i's circle
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) if (i != j) {
                long long dx = bombs[i][0] - bombs[j][0], dy = bombs[i][1] - bombs[j][1];
                long long r = bombs[i][2];
                if (dx * dx + dy * dy <= r * r) adj[i].push_back(j);   // long long: r*r up to 1e10
            }
        int best = 0;
        for (int s = 0; s < n; s++) {                 // BFS from every start bomb
            vector<bool> seen(n, false); seen[s] = true;
            queue<int> q; q.push(s); int cnt = 1;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v : adj[u]) if (!seen[v]) { seen[v] = true; cnt++; q.push(v); }
            }
            best = max(best, cnt);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>> b) {   // transitive closure with Floyd-Warshall
    int n = b.size(); vector<vector<bool>> r(n, vector<bool>(n));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        long long dx = b[i][0]-b[j][0], dy = b[i][1]-b[j][1];
        r[i][j] = dx*dx+dy*dy <= (long long)b[i][2]*b[i][2];
    }
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
    int best = 0; for (int i = 0; i < n; i++) best = max(best, (int)count(r[i].begin(), r[i].end(), true));
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> b{{2,1,3},{6,1,4}}; ok &= Solution().maximumDetonation(b) == 2; }
    { vector<vector<int>> b{{1,1,5},{10,10,5}}; ok &= Solution().maximumDetonation(b) == 1; }
    { vector<vector<int>> b{{1,2,3},{2,3,1},{3,4,2},{4,5,3},{5,6,4}}; ok &= Solution().maximumDetonation(b) == 5; }
    mt19937 rng(2101);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<vector<int>> b(n);
        for (auto &v : b) v = {1 + (int)(rng() % 20), 1 + (int)(rng() % 20), 1 + (int)(rng() % 8)};
        if (Solution().maximumDetonation(b) != brute(b)) { ok = false; cout << "FAIL 2101 brute\n"; }
    }
    cout << (ok ? "OK 2101" : "FAIL 2101") << "\n";
}
