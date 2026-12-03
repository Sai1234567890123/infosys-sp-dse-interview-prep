// LC 3435 Frequencies of Shortest Supersequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> supersequences(vector<string>& words) {
        // Each letter appears once or twice in an SCS: a letter used twice can sit at both ends
        // ("x...x") and satisfies every word containing it. Letters used once must be orderable,
        // i.e. the "a before b" graph restricted to them must have no cycle (a self-loop "aa" too).
        int id[26]; fill(id, id + 26, -1);
        vector<int> letters;
        for (auto& w : words) for (char c : w) if (id[c - 'a'] < 0) { id[c - 'a'] = letters.size(); letters.push_back(c - 'a'); }
        int L = letters.size();
        vector<int> in(L, 0);                         // in[v] = bitmask of u with an edge u -> v ("uv" is a word)
        for (auto& w : words) in[id[w[1] - 'a']] |= 1 << id[w[0] - 'a'];
        int best = INT_MAX;
        vector<int> bestSets;
        for (int dbl = 0; dbl < (1 << L); dbl++) {    // dbl = letters used twice
            int sz = __builtin_popcount(dbl);
            if (sz > best) continue;
            int rem = ((1 << L) - 1) & ~dbl;          // single letters: must be acyclic (Kahn on bitmasks)
            bool progress = true;
            while (rem && progress) {
                progress = false;
                for (int u = 0; u < L; u++)
                    if ((rem >> u & 1) && !(in[u] & rem)) {   // no remaining letter must precede u
                        rem &= ~(1 << u); progress = true;
                    }
            }
            if (rem) continue;                        // a cycle remains
            if (sz < best) { best = sz; bestSets.clear(); }
            bestSets.push_back(dbl);
        }
        vector<vector<int>> res;
        for (int dbl : bestSets) {
            vector<int> f(26, 0);
            for (int i = 0; i < L; i++) f[letters[i]] = (dbl >> i & 1) ? 2 : 1;
            res.push_back(f);
        }
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<string>& words) {
    set<int> ls; for (auto& w : words) for (char c : w) ls.insert(c - 'a');
    vector<int> lv(ls.begin(), ls.end());
    int k = lv.size();
    for (int len = 1; len <= 2 * k; len++) {
        set<vector<int>> found;
        long long total = 1; for (int i = 0; i < len; i++) total *= k;
        for (long long code = 0; code < total; code++) {
            string s; long long c = code;
            for (int i = 0; i < len; i++) { s += char('a' + lv[c % k]); c /= k; }
            bool ok = true;
            for (auto& w : words) { size_t p = s.find(w[0]); if (p == string::npos || s.find(w[1], p + 1) == string::npos) { ok = false; break; } }
            if (ok) { vector<int> f(26, 0); for (char ch : s) f[ch - 'a']++; found.insert(f); }
        }
        if (!found.empty()) return vector<vector<int>>(found.begin(), found.end());
    }
    return {};
}
int main() {
    bool good = true;
    auto check = [&](vector<string> w, vector<vector<int>> exp) {
        auto got = Solution().supersequences(w);
        sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        if (got != exp) { good = false; printf("FAIL 3435 got %d sets exp %d\n", (int)got.size(), (int)exp.size()); }
    };
    auto fv = [](string s) { vector<int> f(26, 0); for (char c : s) f[c - 'a']++; return f; };
    check({"ab","ba"}, {fv("abb"), fv("aab")});
    check({"aa","ac"}, {fv("aac")});
    check({"aa","bb","cc"}, {fv("aabbcc")});
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int k = 1 + rng() % 4;
        set<string> ws;
        int cnt = 1 + rng() % 7;
        for (int i = 0; i < cnt; i++) { string s; s += char('a' + rng() % k); s += char('a' + rng() % k); ws.insert(s); }
        vector<string> w(ws.begin(), ws.end());
        check(w, brute(w));
    }
    {   // worst case: 16 letters, many words, timed
        vector<string> w; for (int a = 0; a < 16; a++) for (int b = 0; b < 16; b++) if (w.size() < 256 && (a * 7 + b * 3) % 5 < 3) w.push_back(string(1, 'a' + a) + char('a' + b));
        auto t0 = clock(); Solution().supersequences(w);
        if (double(clock() - t0) / CLOCKS_PER_SEC > 1.0) { good = false; puts("FAIL 3435 slow"); }
    }
    if (good) puts("OK 3435");
}
