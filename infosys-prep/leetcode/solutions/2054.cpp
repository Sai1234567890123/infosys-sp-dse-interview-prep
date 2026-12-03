// LC 2054 Two Best Non-Overlapping Events
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTwoEvents(vector<vector<int>>& events) {
        int n = events.size();
        sort(events.begin(), events.end());              // sort by start time
        vector<int> starts(n), suf(n + 1, 0);            // suf[i] = best value among events i..n-1
        for (int i = 0; i < n; i++) starts[i] = events[i][0];
        for (int i = n - 1; i >= 0; i--) suf[i] = max(suf[i + 1], events[i][2]);
        int best = 0;
        for (int i = 0; i < n; i++) {
            // first event that starts strictly after this one ends
            int j = upper_bound(starts.begin(), starts.end(), events[i][1]) - starts.begin();
            best = max(best, events[i][2] + suf[j]);     // suf[n] = 0 means "take only this event"
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>> e) {
    int n = e.size(), best = 0;
    for (int i = 0; i < n; i++) {
        best = max(best, e[i][2]);
        for (int j = 0; j < n; j++)
            if (i != j && e[i][1] < e[j][0]) best = max(best, e[i][2] + e[j][2]);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<vector<int>>, int>> ex = {
        {{{1,3,2},{4,5,2},{2,4,3}}, 4}, {{{1,3,2},{4,5,2},{1,5,5}}, 5}, {{{1,5,3},{1,5,1},{6,6,5}}, 8}};
    for (auto &[e, want] : ex) { auto c = e; if (Solution().maxTwoEvents(c) != want) { ok = false; cout << "FAIL 2054 example\n"; } }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 8; vector<vector<int>> e(n);
        for (auto &v : e) { int s = 1 + rng() % 10, len = rng() % 4; v = {s, s + len, 1 + (int)(rng() % 20)}; }
        auto c = e;
        if (Solution().maxTwoEvents(c) != brute(e)) { ok = false; cout << "FAIL 2054 brute\n"; }
    }
    if (ok) cout << "OK 2054\n";
}
