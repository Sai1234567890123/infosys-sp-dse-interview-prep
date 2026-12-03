// LC 2157 Groups of Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par, sz;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        par[b] = a; sz[a] += sz[b];
    }
public:
    vector<int> groupStrings(vector<string>& words) {
        int n = words.size();
        par.resize(n); sz.assign(n, 1);
        iota(par.begin(), par.end(), 0);
        vector<int> mask(n, 0);
        unordered_map<int, int> owner;             // word mask -> some word with that exact set
        for (int i = 0; i < n; i++) {
            for (char c : words[i]) mask[i] |= 1 << (c - 'a');
            auto it = owner.find(mask[i]);
            if (it != owner.end()) unite(i, it->second);   // same letter set: replace a letter by itself
            else owner[mask[i]] = i;
        }
        unordered_map<int, int> wild;              // mask with one letter removed -> some word
        for (int i = 0; i < n; i++) {
            for (int b = 0; b < 26; b++) {
                if (!(mask[i] >> b & 1)) continue;
                int sub = mask[i] ^ (1 << b);
                auto it = owner.find(sub);
                if (it != owner.end()) unite(i, it->second);  // delete a letter (add is the reverse)
                auto w = wild.find(sub);                       // same set after removing one letter each:
                if (w != wild.end()) unite(i, w->second);      // the two words differ by a replacement
                else wild[sub] = i;
            }
        }
        int groups = 0, biggest = 0;
        for (int i = 0; i < n; i++)
            if (find(i) == i) { groups++; biggest = max(biggest, sz[i]); }
        return {groups, biggest};
    }
};
// ---- tests ----
vector<int> brute(const vector<string>& w) {
    int n = w.size(); vector<int> m(n, 0);
    for (int i = 0; i < n; i++) for (char c : w[i]) m[i] |= 1 << (c - 'a');
    auto conn = [&](int a, int b) {
        int x = m[a], y = m[b], pa = __builtin_popcount(x), pb = __builtin_popcount(y), common = __builtin_popcount(x & y);
        if (pa == pb) return common >= pa - 1;              // replace (including with itself)
        if (abs(pa - pb) == 1) return common == min(pa, pb); // add or delete
        return false;
    };
    vector<int> seen(n, 0); int groups = 0, best = 0;
    for (int s = 0; s < n; s++) if (!seen[s]) {
        groups++; int cnt = 0; queue<int> q; q.push(s); seen[s] = 1;
        while (!q.empty()) { int u = q.front(); q.pop(); cnt++; for (int v = 0; v < n; v++) if (!seen[v] && conn(u, v)) { seen[v] = 1; q.push(v); } }
        best = max(best, cnt);
    }
    return {groups, best};
}
int main() {
    bool ok = true;
    { vector<string> w{"a","b","ab","cde"}; if (Solution().groupStrings(w) != vector<int>{2,3}) ok = false; }
    { vector<string> w{"a","ab","abc"}; if (Solution().groupStrings(w) != vector<int>{1,3}) ok = false; }
    mt19937 rng(151);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<string> w(n);
        for (auto &s : w) { int m = 0; while (!m) m = rng() % 32; for (int b = 0; b < 5; b++) if (m >> b & 1) s += char('a' + b); shuffle(s.begin(), s.end(), rng); }
        if (brute(w) != Solution().groupStrings(w)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2157" : "FAIL 2157") << "\n";
}
