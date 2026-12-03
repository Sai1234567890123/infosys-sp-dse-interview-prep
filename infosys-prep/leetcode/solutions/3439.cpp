// LC 3439 Reschedule Meetings for Maximum Free Time I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFreeTime(int eventTime, int k, vector<int>& startTime, vector<int>& endTime) {
        int n = startTime.size();
        // n+1 free gaps: before the first meeting, between meetings, after the last one
        vector<int> gap(n + 1);
        gap[0] = startTime[0];
        for (int i = 1; i < n; i++) gap[i] = startTime[i] - endTime[i - 1];
        gap[n] = eventTime - endTime[n - 1];
        // moving k consecutive meetings to one side merges k+1 consecutive gaps
        long long sum = 0, best = 0;
        for (int i = 0; i <= n; i++) {
            sum += gap[i];
            if (i >= k + 1) sum -= gap[i - k - 1];   // keep a window of k+1 gaps
            best = max(best, sum);
        }
        return (int)best;
    }
};
// ---- tests ----
int E, K, bestB; vector<int> S, D;
void rec(int i, int earliest, int moved, vector<int>& st) {
    int n = S.size();
    if (moved > K) return;
    if (i == n) {
        int prev = 0, g = 0;
        for (int j = 0; j < n; j++) { g = max(g, st[j] - prev); prev = st[j] + D[j]; }
        g = max(g, E - prev); bestB = max(bestB, g); return;
    }
    for (int s = earliest; s + D[i] <= E; s++) { st[i] = s; rec(i + 1, s + D[i], moved + (s != S[i]), st); }
}
int main() {
    bool ok = true;
    { vector<int> s{1,3}, e{2,5}; ok &= Solution().maxFreeTime(5, 1, s, e) == 2; }
    { vector<int> s{0,2,9}, e{1,4,10}; ok &= Solution().maxFreeTime(10, 1, s, e) == 6; }
    { vector<int> s{0,1,2,3,4}, e{1,2,3,4,5}; ok &= Solution().maxFreeTime(5, 2, s, e) == 0; }
    mt19937 rng(37);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 3; E = n + rng() % 8; K = 1 + rng() % n;
        // random non-overlapping meetings: pick 2n sorted points with distinct start/end per meeting
        vector<int> s(n), e(n); int t = 0; bool good = true;
        for (int i = 0; i < n; i++) { s[i] = t + rng() % 3; e[i] = s[i] + 1 + rng() % 2; t = e[i]; }
        if (t > E) good = false;
        if (!good) continue;
        S = s; D.assign(n, 0); for (int i = 0; i < n; i++) D[i] = e[i] - s[i];
        bestB = 0; vector<int> st(n); rec(0, 0, 0, st);
        if (Solution().maxFreeTime(E, K, s, e) != bestB) ok = false;
    }
    cout << (ok ? "OK 3439" : "FAIL 3439") << "\n";
}
