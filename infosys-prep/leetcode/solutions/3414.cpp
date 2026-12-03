// LC 3414 Maximum Score of Non-overlapping Intervals
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct Best {
        long long score = 0;
        vector<int> ids;                       // chosen original indices, sorted ascending
    };
    // better = higher score, then lexicographically smaller index list
    static bool better(const Best& a, const Best& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.ids < b.ids;
    }
public:
    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return intervals[a][0] < intervals[b][0]; });
        vector<int> lefts(n);
        for (int i = 0; i < n; i++) lefts[i] = intervals[ord[i]][0];
        // nxt[i] = first position (in left-sorted order) whose start is strictly after interval i's end
        vector<int> nxt(n);
        for (int i = 0; i < n; i++)
            nxt[i] = upper_bound(lefts.begin(), lefts.end(), intervals[ord[i]][1]) - lefts.begin();
        // dp[j][i] = best choice of at most j intervals among positions i..n-1
        vector<vector<Best>> dp(5, vector<Best>(n + 1));
        for (int j = 1; j <= 4; j++)
            for (int i = n - 1; i >= 0; i--) {
                Best skip = dp[j][i + 1];
                Best take = dp[j - 1][nxt[i]];
                take.score += intervals[ord[i]][2];
                take.ids.insert(lower_bound(take.ids.begin(), take.ids.end(), ord[i]), ord[i]);
                dp[j][i] = better(take, skip) ? take : skip;
            }
        return dp[4][0].ids;
    }
};
// ---- tests ----
vector<int> brute(const vector<vector<int>>& iv) {
    int n = iv.size(); long long bs = -1; vector<int> bi;
    for (int mask = 1; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) > 4) continue;
        vector<int> ids; for (int i = 0; i < n; i++) if (mask >> i & 1) ids.push_back(i);
        bool okk = true; long long s = 0;
        for (int a : ids) { s += iv[a][2]; for (int b : ids) if (a < b && !(iv[a][1] < iv[b][0] || iv[b][1] < iv[a][0])) okk = false; }
        if (!okk) continue;
        if (s > bs || (s == bs && ids < bi)) { bs = s; bi = ids; }
    }
    return bi;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> iv = {{1,3,2},{4,5,2},{1,5,5},{6,9,3},{6,7,1},{8,9,1}};
        if (Solution().maximumWeight(iv) != vector<int>{2,3}) { ok = false; cout << "FAIL 3414 ex1\n"; }
    }
    {
        vector<vector<int>> iv = {{5,8,1},{6,7,7},{4,7,3},{9,10,6},{7,8,2},{11,14,3},{3,5,5}};
        if (Solution().maximumWeight(iv) != vector<int>{1,3,5,6}) { ok = false; cout << "FAIL 3414 ex2\n"; }
    }
    mt19937 rng(3414);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 9 + 1; vector<vector<int>> iv(n);
        for (auto& v : iv) { int l = rng() % 12 + 1, r = l + rng() % 4; v = {l, r, (int)(rng() % 4 + 1)}; }
        auto a = Solution().maximumWeight(iv), b = brute(iv);
        if (a != b) { ok = false; cout << "FAIL 3414 random\n"; }
    }
    if (ok) cout << "OK 3414\n";
}
