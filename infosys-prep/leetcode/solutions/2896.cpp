// LC 2896 Apply Operations to Make Two Strings Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(string s1, string s2, int x) {
        vector<int> p;                              // positions where the strings differ
        for (int i = 0; i < (int)s1.size(); i++) if (s1[i] != s2[i]) p.push_back(i);
        int m = p.size();
        if (m % 2) return -1;                       // every operation flips 2 bits: parity never changes
        if (m == 0) return 0;
        // work with doubled costs: an element fixed by a "far pair" (cost x per pair) costs x/2 -> x doubled
        vector<long long> dp(m + 1, 0);
        dp[1] = x;
        for (int i = 2; i <= m; i++) {
            dp[i] = min(dp[i-1] + x,                                 // p[i-1] goes in a cost-x pair
                        dp[i-2] + 2LL * (p[i-1] - p[i-2]));          // fix p[i-2], p[i-1] with adjacent flips
        }
        return dp[m] / 2;
    }
};
// ---- tests ----
int brute(const string& s1, const string& s2, int x) {   // Dijkstra over all 2^n strings
    int n = s1.size(), a = 0, b = 0;
    for (int i = 0; i < n; i++) { a |= (s1[i] - '0') << i; b |= (s2[i] - '0') << i; }
    vector<int> d(1 << n, INT_MAX); d[a] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq; pq.push({0, a});
    while (!pq.empty()) {
        auto [c, u] = pq.top(); pq.pop(); if (c > d[u]) continue;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            int v = u ^ (1 << i) ^ (1 << j), w = (j == i + 1) ? min(1, x) : x;
            if (c + w < d[v]) { d[v] = c + w; pq.push({d[v], v}); }
        }
    }
    return d[b] == INT_MAX ? -1 : d[b];
}
int main() {
    bool ok = true;
    ok &= Solution().minOperations("1100011000", "0101001010", 2) == 4;
    ok &= Solution().minOperations("10110", "00011", 4) == -1;
    if (!ok) { cout << "FAIL 2896 examples\n"; return 0; }
    mt19937 rng(13);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 9, x = 1 + rng() % 6; string s1(n, '0'), s2(n, '0');
        for (int i = 0; i < n; i++) { s1[i] = '0' + rng() % 2; s2[i] = '0' + rng() % 2; }
        if (Solution().minOperations(s1, s2, x) != brute(s1, s2, x)) { cout << "FAIL 2896 brute\n"; return 0; }
    }
    cout << "OK 2896\n";
}
