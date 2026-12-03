// LC 3389 Minimum Operations to Make Character Frequencies Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int makeStringGood(string s) {
        vector<int> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        int mx = *max_element(cnt.begin(), cnt.end());
        int best = INT_MAX;
        for (int f = 1; f <= mx; f++) {          // final common frequency
            // dp[c] = min cost for letters 0..i when letter i ends with count 0 (c=0) or f (c=1)
            long long dp[2], nd[2];
            int excess[2];                        // excess of the previous letter for each choice
            for (int i = 0; i < 26; i++) {
                for (int c = 0; c < 2; c++) {
                    int target = c ? f : 0;
                    nd[c] = LLONG_MAX;
                    for (int pc = 0; pc < (i ? 2 : 1); pc++) {
                        long long base = i ? dp[pc] : 0;
                        int carry = i ? excess[pc] : 0;   // surplus of letter i-1 (already paid 1 each)
                        long long cost;
                        if (cnt[i] >= target) cost = cnt[i] - target;            // delete or shift surplus
                        else {
                            int need = target - cnt[i];
                            cost = need - min(need, carry);                      // shifted chars fill for free
                        }
                        nd[c] = min(nd[c], base + cost);
                    }
                }
                dp[0] = nd[0]; dp[1] = nd[1];
                excess[0] = cnt[i];                       // letter i dropped entirely
                excess[1] = max(0, cnt[i] - f);
            }
            best = min<long long>(best, min(dp[0], dp[1]));
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s) {   // BFS over count vectors of letters a..e
    const int L = 5, CAP = 8;
    vector<int> st(L, 0); for (char c : s) st[c - 'a']++;
    auto enc = [&](const vector<int>& v) { int x = 0; for (int i = 0; i < L; i++) x = x * (CAP + 1) + v[i]; return x; };
    auto good = [&](const vector<int>& v) { int f = 0; for (int x : v) if (x) { if (f && x != f) return false; f = x; } return true; };
    map<int, int> dist; queue<vector<int>> q; dist[enc(st)] = 0; q.push(st);
    while (!q.empty()) {
        auto v = q.front(); q.pop(); int d = dist[enc(v)];
        if (good(v)) return d;
        vector<vector<int>> nx;
        for (int i = 0; i < L; i++) {
            if (v[i] > 0) { auto w = v; w[i]--; nx.push_back(w); if (i + 1 < L) { w[i + 1]++; nx.push_back(w); } }
            if (v[i] < CAP) { auto w = v; w[i]++; nx.push_back(w); }
        }
        for (auto& w : nx) { bool okc = true; for (int x : w) if (x > CAP) okc = false; if (okc && !dist.count(enc(w))) { dist[enc(w)] = d + 1; q.push(w); } }
    }
    return -1;
}
int main() {
    bool ok = true;
    vector<string> in = {"acab","wddw","aaabc"}; vector<int> out = {1,0,2};
    for (int i = 0; i < 3; i++) if (Solution().makeStringGood(in[i]) != out[i]) { ok = false; cout << "FAIL 3389 ex" << i + 1 << "\n"; }
    mt19937 rng(3389);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 9 + 3; string s; vector<int> c(4, 0);
        while ((int)s.size() < n) { int x = rng() % 4; if (c[x] < 6) { c[x]++; s += char('a' + x); } }
        if (Solution().makeStringGood(s) != brute(s)) { ok = false; cout << "FAIL 3389 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 3389\n";
}
