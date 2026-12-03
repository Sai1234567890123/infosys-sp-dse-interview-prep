// LC 1626 Best Team With No Conflicts
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int bestTeamScore(vector<int>& scores, vector<int>& ages) {
        int n = scores.size();
        vector<pair<int,int>> p(n);
        for (int i = 0; i < n; i++) p[i] = {ages[i], scores[i]};
        sort(p.begin(), p.end());                    // by age, ties by score
        // after sorting, a team is valid iff scores are non-decreasing along the order
        vector<int> dp(n);                           // dp[i] = best team whose last (oldest) player is i
        int best = 0;
        for (int i = 0; i < n; i++) {
            dp[i] = p[i].second;
            for (int j = 0; j < i; j++)
                if (p[j].second <= p[i].second) dp[i] = max(dp[i], dp[j] + p[i].second);
            best = max(best, dp[i]);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& s, vector<int>& a) {
    int n = s.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) {
        bool okk = true; int sum = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { sum += s[i];
            for (int j = 0; j < n; j++) if (m >> j & 1) if (a[i] < a[j] && s[i] > s[j]) okk = false; }
        if (okk) best = max(best, sum);
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> s1 = {1,3,5,10,15}, a1 = {1,2,3,4,5}, s2 = {4,5,6,5}, a2 = {2,1,2,1}, s3 = {1,2,3,5}, a3 = {8,9,10,1};
    ok &= sol.bestTeamScore(s1, a1) == 34;
    ok &= sol.bestTeamScore(s2, a2) == 16;
    ok &= sol.bestTeamScore(s3, a3) == 6;
    mt19937 rng(19);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> s(n), a(n);
        for (int i = 0; i < n; i++) { s[i] = rng() % 8 + 1; a[i] = rng() % 5 + 1; }
        if (sol.bestTeamScore(s, a) != brute(s, a)) ok = false;
    }
    puts(ok ? "OK 1626" : "FAIL 1626");
}
