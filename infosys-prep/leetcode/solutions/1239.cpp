// LC 1239 Maximum Length of a Concatenated String with Unique Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int best = 0;
    void dfs(const vector<int>& masks, int i, int cur) {
        best = max(best, __builtin_popcount(cur));
        for (int j = i; j < (int)masks.size(); j++)
            if (!(cur & masks[j])) dfs(masks, j + 1, cur | masks[j]);   // take word j only if no letter repeats
    }
public:
    int maxLength(vector<string>& arr) {
        vector<int> masks;
        for (auto& s : arr) {
            int m = 0; bool good = true;
            for (char c : s) { int b = 1 << (c - 'a'); if (m & b) { good = false; break; } m |= b; }
            if (good) masks.push_back(m);          // words with a repeated letter can never be used
        }
        dfs(masks, 0, 0);
        return best;
    }
};
// ---- tests ----
int brute(vector<string>& a) {
    int n = a.size(), best = 0;
    for (int s = 0; s < (1 << n); s++) { string t; for (int i = 0; i < n; i++) if (s >> i & 1) t += a[i];
        set<char> c(t.begin(), t.end()); if (c.size() == t.size()) best = max(best, (int)t.size()); }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<string>> in = {{"un","iq","ue"},{"cha","r","act","ers"},{"abcdefghijklmnopqrstuvwxyz"}}; vector<int> out = {4,6,26};
    for (int i = 0; i < 3; i++) if (Solution().maxLength(in[i]) != out[i]) { ok = false; cout << "FAIL 1239 ex" << i + 1 << "\n"; }
    mt19937 rng(8);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<string> a(n);
        for (auto& s : a) { int L = rng() % 4 + 1; for (int j = 0; j < L; j++) s += char('a' + rng() % 8); }
        if (Solution().maxLength(a) != brute(a)) { ok = false; cout << "FAIL 1239 brute\n"; }
    }
    if (ok) cout << "OK 1239\n";
}
