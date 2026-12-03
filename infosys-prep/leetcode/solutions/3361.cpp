// LC 3361 Shift Distance Between Two Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long shiftDistance(string s, string t, vector<int>& nextCost, vector<int>& previousCost) {
        // cost[a][b] = cheaper of going only forward or only backward around the 26-letter circle
        long long cost[26][26];
        for (int a = 0; a < 26; a++) {
            long long f = 0, c = a;
            for (int b = 0; b < 26; b++) cost[a][b] = 0;
            for (int step = 1; step < 26; step++) { f += nextCost[c]; c = (c + 1) % 26; cost[a][c] = f; }
            long long g = 0; c = a;
            for (int step = 1; step < 26; step++) { g += previousCost[c]; c = (c + 25) % 26; cost[a][c] = min(cost[a][c], g); }
        }
        long long total = 0;
        for (size_t i = 0; i < s.size(); i++) total += cost[s[i] - 'a'][t[i] - 'a'];
        return total;
    }
};
// ---- tests ----
long long brute(const string& s, const string& t, const vector<int>& nx, const vector<int>& pv) {
    // Dijkstra over 26 letters (also allows mixing directions; must not beat a single direction)
    long long tot = 0;
    for (size_t i = 0; i < s.size(); i++) {
        vector<long long> d(26, LLONG_MAX); d[s[i] - 'a'] = 0;
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq; pq.push({0, s[i] - 'a'});
        while (!pq.empty()) { auto [w, u] = pq.top(); pq.pop(); if (w > d[u]) continue;
            int v1 = (u + 1) % 26, v2 = (u + 25) % 26;
            if (w + nx[u] < d[v1]) { d[v1] = w + nx[u]; pq.push({d[v1], v1}); }
            if (w + pv[u] < d[v2]) { d[v2] = w + pv[u]; pq.push({d[v2], v2}); } }
        tot += d[t[i] - 'a'];
    }
    return tot;
}
int main() {
    bool ok = true;
    vector<int> n1(26, 0), p1(26, 0); n1[0] = 100; p1[0] = 1; p1[1] = 100;
    if (Solution().shiftDistance("abab", "baba", n1, p1) != 2) { ok = false; cout << "FAIL 3361 ex1\n"; }
    vector<int> n2(26, 1), p2(26, 1);
    if (Solution().shiftDistance("leet", "code", n2, p2) != 31) { ok = false; cout << "FAIL 3361 ex2\n"; }
    mt19937 rng(8);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 5 + 1; string s, u; for (int i = 0; i < n; i++) { s += char('a' + rng() % 26); u += char('a' + rng() % 26); }
        vector<int> nx(26), pv(26); for (int i = 0; i < 26; i++) { nx[i] = rng() % 1000000000; pv[i] = rng() % 1000000000; }
        if (Solution().shiftDistance(s, u, nx, pv) != brute(s, u, nx, pv)) { ok = false; cout << "FAIL 3361 brute\n"; break; }
    }
    if (ok) cout << "OK 3361\n";
}
