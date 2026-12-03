// LC 1202 Smallest String With Swaps
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        par.resize(n); iota(par.begin(), par.end(), 0);
        for (auto& p : pairs) par[find(p[0])] = find(p[1]);   // swappable indices share a component
        unordered_map<int, vector<int>> groups;               // root -> indices (in increasing order)
        for (int i = 0; i < n; i++) groups[find(i)].push_back(i);
        for (auto& [r, idx] : groups) {
            string chars;
            for (int i : idx) chars += s[i];
            sort(chars.begin(), chars.end());                  // any order is reachable inside a component
            for (size_t j = 0; j < idx.size(); j++) s[idx[j]] = chars[j];   // smallest letters go first
        }
        return s;
    }
};
// ---- tests ----
string brute(string s, vector<vector<int>> pairs) {
    set<string> seen{s}; queue<string> q; q.push(s); string best = s;
    while (!q.empty()) {
        string t = q.front(); q.pop(); best = min(best, t);
        for (auto& p : pairs) { string u = t; swap(u[p[0]], u[p[1]]); if (seen.insert(u).second) q.push(u); }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{0,3},{1,2}}; ok &= Solution().smallestStringWithSwaps("dcab", p) == "bacd"; }
    { vector<vector<int>> p{{0,3},{1,2},{0,2}}; ok &= Solution().smallestStringWithSwaps("dcab", p) == "abcd"; }
    { vector<vector<int>> p{{0,1},{1,2}}; ok &= Solution().smallestStringWithSwaps("cba", p) == "abc"; }
    mt19937 rng(13);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 4;
        int m = rng() % 5; vector<vector<int>> p(m); for (auto& e : p) e = {(int)(rng() % n), (int)(rng() % n)};
        if (Solution().smallestStringWithSwaps(s, p) != brute(s, p)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1202" : "FAIL 1202") << "\n";
}
