// LC 517 Super Washing Machines
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinMoves(vector<int>& machines) {
        int n = machines.size();
        long long total = accumulate(machines.begin(), machines.end(), 0LL);
        if (total % n) return -1;                      // cannot split evenly
        long long avg = total / n, flow = 0, ans = 0;
        for (int x : machines) {
            long long extra = x - avg;                 // dresses this machine must give away (negative = receive)
            flow += extra;                             // dresses that must cross the boundary to its right
            // a boundary passes at most 1 dress per move; a machine sends at most 1 dress per move
            ans = max({ans, llabs(flow), extra});
        }
        return (int)ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {                      // BFS over states; each machine: stay, give left, give right
    int n = a.size(); long long t = accumulate(a.begin(), a.end(), 0LL);
    if (t % n) return -1;
    vector<int> goal(n, t / n);
    map<vector<int>, int> d{{a, 0}}; queue<vector<int>> q; q.push(a);
    while (!q.empty()) {
        auto s = q.front(); q.pop(); if (s == goal) return d[s];
        int total = 1; for (int i = 0; i < n; i++) total *= 3;
        for (int code = 1; code < total; code++) {
            vector<int> ns = s; int c = code; bool valid = true;
            for (int i = 0; i < n; i++, c /= 3) {
                int ch = c % 3; if (!ch) continue;
                if (s[i] == 0) { valid = false; break; }
                int to = ch == 1 ? i - 1 : i + 1;
                if (to < 0 || to >= n) { valid = false; break; }
                ns[i]--; ns[to]++;
            }
            if (valid && !d.count(ns)) { d[ns] = d[s] + 1; q.push(ns); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{1,0,5}; ok &= Solution().findMinMoves(a) == 3; }
    { vector<int> a{0,3,0}; ok &= Solution().findMinMoves(a) == 2; }
    { vector<int> a{0,2,0}; ok &= Solution().findMinMoves(a) == -1; }
    if (!ok) cout << "FAIL 517 example\n";
    mt19937 rng(137);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> a(n); for (auto &x : a) x = rng() % 5;
        if (Solution().findMinMoves(a) != brute(a)) { ok = false; cout << "FAIL 517 brute\n"; }
    }
    if (ok) cout << "OK 517\n";
}
