// LC 621 Task Scheduler
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        int cnt[26] = {0};
        for (char c : tasks) cnt[c - 'A']++;
        int maxCnt = *max_element(cnt, cnt + 26);
        int numMax = count(cnt, cnt + 26, maxCnt);     // labels tied for the highest count
        // frame: (maxCnt-1) blocks of length n+1, then a last row with the tied labels
        int frame = (maxCnt - 1) * (n + 1) + numMax;
        return max(frame, (int)tasks.size());          // no idles needed if tasks overfill the frame
    }
};
// ---- tests ----
// brute: exhaustive search over (remaining counts, cooldown left) for tiny inputs
map<pair<vector<int>,vector<int>>, int> memo;
int brute(vector<int> c, vector<int> cd, int n) {
    bool done = true; for (int x : c) if (x) done = false;
    if (done) return 0;
    auto key = make_pair(c, cd);
    if (memo.count(key)) return memo[key];
    int best = INT_MAX;
    vector<int> nd(cd.size()); for (size_t i = 0; i < cd.size(); i++) nd[i] = max(0, cd[i] - 1);
    if (nd != cd) best = 1 + brute(c, nd, n);  // idle only if some cooldown is still running
    for (size_t i = 0; i < c.size(); i++) if (c[i] && cd[i] == 0) {
        auto c2 = c; c2[i]--; auto d2 = nd; d2[i] = n;
        best = min(best, 1 + brute(c2, d2, n));
    }
    return memo[key] = best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<char>,int,int>> ex = {{{'A','A','A','B','B','B'},2,8},{{'A','C','A','B','D','B'},1,6},{{'A','A','A','B','B','B'},3,10}};
    for (auto& [t, n, e] : ex) if (Solution().leastInterval(t, n) != e) { ok = false; printf("FAIL 621 example\n"); }
    mt19937 rng(9);
    for (int it = 0; it < 300; it++) {
        int types = rng()%3+1, n = rng()%4; vector<int> c(types); vector<char> t;
        for (int i = 0; i < types; i++) { c[i] = rng()%4+1; for (int j = 0; j < c[i]; j++) t.push_back('A'+i); }
        shuffle(t.begin(), t.end(), rng); memo.clear();
        int b = brute(c, vector<int>(types, 0), n);
        if (Solution().leastInterval(t, n) != b) { ok = false; printf("FAIL 621 brute\n"); break; }
    }
    if (ok) printf("OK 621\n");
}
