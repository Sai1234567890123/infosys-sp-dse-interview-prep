// LC 2285 Maximum Total Importance of Roads
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumImportance(int n, vector<vector<int>>& roads) {
        // city value v is added once per road touching it: total = sum(value[c] * degree[c])
        vector<long long> deg(n, 0);
        for (auto &r : roads) { deg[r[0]]++; deg[r[1]]++; }
        sort(deg.begin(), deg.end());              // smallest degree gets value 1, largest gets n
        long long total = 0;
        for (int i = 0; i < n; i++) total += deg[i] * (i + 1);
        return total;
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>> roads) {
    vector<int> v(n); iota(v.begin(), v.end(), 1); long long best = 0;
    do {
        long long s = 0; for (auto &r : roads) s += v[r[0]] + v[r[1]];
        best = max(best, s);
    } while (next_permutation(v.begin(), v.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{0,1},{1,2},{2,3},{0,2},{1,3},{2,4}}; ok &= Solution().maximumImportance(5, r) == 43; }
    { vector<vector<int>> r{{0,3},{2,4},{1,3}}; ok &= Solution().maximumImportance(5, r) == 20; }
    mt19937 rng(2285);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 6; vector<vector<int>> r;
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (rng() % 2) r.push_back({a, b});
        if (r.empty()) r.push_back({0, 1});
        if (Solution().maximumImportance(n, r) != brute(n, r)) { ok = false; cout << "FAIL 2285 brute\n"; }
    }
    cout << (ok ? "OK 2285" : "FAIL 2285") << "\n";
}
