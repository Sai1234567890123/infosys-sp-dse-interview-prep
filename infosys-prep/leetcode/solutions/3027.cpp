// LC 3027 Find the Number of Ways to Place People II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfPairs(vector<vector<int>>& points) {
        // x ascending; for equal x, y descending, so an upper-left point always comes before
        // any valid lower-right partner
        sort(points.begin(), points.end(), [](auto& a, auto& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        int n = points.size(), ans = 0;
        for (int i = 0; i < n; i++) {              // Alice = points[i]
            long long maxY = LLONG_MIN;            // highest y of a Bob candidate seen so far
            for (int j = i + 1; j < n; j++) {
                int y = points[j][1];
                if (y > points[i][1]) continue;    // above Alice: cannot be lower-right
                // any earlier candidate with y >= this y would sit inside this fence
                if (y > maxY) { ans++; maxY = y; }
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p) {
    int n = p.size(), cnt = 0;
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
        if (a == b) continue;
        if (!(p[a][0] <= p[b][0] && p[a][1] >= p[b][1])) continue;
        bool bad = false;
        for (int c = 0; c < n && !bad; c++) {
            if (c == a || c == b) continue;
            if (p[c][0] >= p[a][0] && p[c][0] <= p[b][0] && p[c][1] <= p[a][1] && p[c][1] >= p[b][1]) bad = true;
        }
        if (!bad) cnt++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,1},{2,2},{3,3}}; ok &= Solution().numberOfPairs(p) == 0; }
    { vector<vector<int>> p{{6,2},{4,4},{2,6}}; ok &= Solution().numberOfPairs(p) == 2; }
    { vector<vector<int>> p{{3,1},{1,3},{1,1}}; ok &= Solution().numberOfPairs(p) == 2; }
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 10, R = 2 + rng() % 5;
        set<pair<int,int>> s; while ((int)s.size() < n && (int)s.size() < R * R) s.insert({(int)(rng() % R) - 2, (int)(rng() % R) - 2});
        vector<vector<int>> p; for (auto& q : s) p.push_back({q.first, q.second});
        shuffle(p.begin(), p.end(), rng);
        if (p.size() < 2) continue;
        int got = Solution().numberOfPairs(p);
        if (got != brute(p)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3027" : "FAIL 3027") << "\n";
}
