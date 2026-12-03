// LC 1943 Describe the Painting
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<long long>> splitPainting(vector<vector<int>>& segments) {
        map<int, long long> diff;                  // sorted boundary points -> change in color sum
        for (auto& s : segments) { diff[s[0]] += s[2]; diff[s[1]] -= s[2]; }
        vector<vector<long long>> res;
        long long sum = 0, prev = -1;
        for (auto& [x, d] : diff) {
            // every start/end is a boundary even if the sum does not change (the color SET changes)
            if (prev != -1 && sum > 0) res.push_back({prev, x, sum});
            sum += d;
            prev = x;
        }
        return res;
    }
};
// ---- tests ----
vector<vector<long long>> brute(vector<vector<int>>& seg) {   // per unit cell color sets, merge equal neighbours
    int M = 0; for (auto& s : seg) M = max(M, s[1]);
    vector<set<int>> cell(M + 1);
    for (auto& s : seg) for (int x = s[0]; x < s[1]; x++) cell[x].insert(s[2]);
    vector<vector<long long>> r;
    for (int x = 0; x < M; x++) {
        if (cell[x].empty()) continue;
        if (x > 0 && cell[x] == cell[x - 1] && !r.empty() && r.back()[1] == x) { r.back()[1] = x + 1; continue; }
        long long s = 0; for (int c : cell[x]) s += c; r.push_back({x, x + 1, s});
    }
    return r;
}
vector<vector<long long>> sorted(vector<vector<long long>> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<vector<int>> s{{1,4,5},{4,7,7},{1,7,9}}; ok &= sorted(Solution().splitPainting(s)) == vector<vector<long long>>{{1,4,14},{4,7,16}}; }
    { vector<vector<int>> s{{1,7,9},{6,8,15},{8,10,7}}; ok &= sorted(Solution().splitPainting(s)) == vector<vector<long long>>{{1,6,9},{6,7,24},{7,8,15},{8,10,7}}; }
    { vector<vector<int>> s{{1,4,5},{1,4,7},{4,7,1},{4,7,11}}; ok &= sorted(Solution().splitPainting(s)) == vector<vector<long long>>{{1,4,12},{4,7,12}}; }
    mt19937 rng(127);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> s; vector<int> cols(20); iota(cols.begin(), cols.end(), 1); shuffle(cols.begin(), cols.end(), rng);
        for (int i = 0; i < n; i++) { int a = 1 + rng() % 12, b = a + 1 + rng() % 5; s.push_back({a, b, cols[i]}); }
        if (sorted(Solution().splitPainting(s)) != sorted(brute(s))) ok = false;
    }
    cout << (ok ? "OK 1943" : "FAIL 1943") << "\n";
}
