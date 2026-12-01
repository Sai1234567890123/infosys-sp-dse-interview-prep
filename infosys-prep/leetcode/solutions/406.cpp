// LC 406 Queue Reconstruction by Height
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        // tallest first; among equal heights, smaller k first
        sort(people.begin(), people.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] > b[0] : a[1] < b[1];
        });
        vector<vector<int>> q;
        // everyone already placed is >= the current person, so inserting at index k
        // gives exactly k taller-or-equal people in front; shorter people added later don't count
        for (auto& p : people) q.insert(q.begin() + p[1], p);
        return q;
    }
};
// ---- tests ----
bool valid(vector<vector<int>> in, vector<vector<int>> q) {
    auto a = in, b = q; sort(a.begin(), a.end()); sort(b.begin(), b.end()); if (a != b) return false;
    for (size_t i = 0; i < q.size(); i++) { int c = 0; for (size_t j = 0; j < i; j++) c += q[j][0] >= q[i][0]; if (c != q[i][1]) return false; }
    return true;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{7,0},{4,4},{7,1},{5,0},{6,1},{5,2}}; ok &= Solution().reconstructQueue(p) == vector<vector<int>>({{5,0},{7,0},{5,2},{6,1},{4,4},{7,1}}); }
    { vector<vector<int>> p{{6,0},{5,0},{4,0},{3,2},{2,2},{1,4}}; ok &= Solution().reconstructQueue(p) == vector<vector<int>>({{4,0},{5,0},{2,2},{3,2},{1,4},{6,0}}); }
    mt19937 rng(157);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> h(n); for (auto& x : h) x = rng() % 6;
        vector<vector<int>> p;   // build a real queue, then compute each k
        for (int i = 0; i < n; i++) { int c = 0; for (int j = 0; j < i; j++) c += h[j] >= h[i]; p.push_back({h[i], c}); }
        shuffle(p.begin(), p.end(), rng); auto in = p;
        if (!valid(in, Solution().reconstructQueue(p))) ok = false;
    }
    cout << (ok ? "OK 406" : "FAIL 406") << "\n";
}
