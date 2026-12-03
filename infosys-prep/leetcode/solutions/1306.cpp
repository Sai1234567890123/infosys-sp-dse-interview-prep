// LC 1306 Jump Game III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canReach(vector<int>& arr, int start) {
        int n = arr.size();
        vector<bool> seen(n, false);
        queue<int> q; q.push(start); seen[start] = true;
        while (!q.empty()) {                       // BFS over indices; each index visited once
            int i = q.front(); q.pop();
            if (arr[i] == 0) return true;
            for (int j : {i + arr[i], i - arr[i]})
                if (j >= 0 && j < n && !seen[j]) { seen[j] = true; q.push(j); }
        }
        return false;
    }
};
// ---- tests ----
bool brute(vector<int>& a, int st) {   // repeat "mark everything reachable" until no change
    int n = a.size(); vector<bool> r(n); r[st] = true; bool ch = true;
    while (ch) { ch = false;
        for (int i = 0; i < n; i++) if (r[i]) for (int j : {i + a[i], i - a[i]}) if (j >= 0 && j < n && !r[j]) { r[j] = true; ch = true; } }
    for (int i = 0; i < n; i++) if (r[i] && a[i] == 0) return true;
    return false;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, bool>> ex = {{{4,2,3,0,3,1,2}, 5, true}, {{4,2,3,0,3,1,2}, 0, true}, {{3,0,2,1,2}, 2, false}};
    for (auto& [a, st, e] : ex) { Solution s; auto b = a; if (s.canReach(b, st) != e) { ok = false; cout << "FAIL 1306 example\n"; } }
    mt19937 rng(1306);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (int& x : a) x = rng() % n;
        int st = rng() % n; Solution s;
        if (s.canReach(a, st) != brute(a, st)) { ok = false; cout << "FAIL 1306 brute\n"; }
    }
    if (ok) cout << "OK 1306\n";
}
