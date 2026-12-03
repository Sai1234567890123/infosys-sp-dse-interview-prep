// LC 943 Find the Shortest Superstring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shortestSuperstring(vector<string>& words) {
        int n = words.size();
        // ov[i][j] = longest suffix of words[i] that is a prefix of words[j]
        vector<vector<int>> ov(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j)
            for (int L = min(words[i].size(), words[j].size()); L > 0; L--)
                if (words[i].compare(words[i].size() - L, L, words[j], 0, L) == 0) { ov[i][j] = L; break; }
        // dp[mask][last] = max total overlap of a chain using words in mask, ending with word last
        int full = 1 << n;
        vector<vector<int>> dp(full, vector<int>(n, -1)), par(full, vector<int>(n, -1));
        for (int i = 0; i < n; i++) dp[1 << i][i] = 0;
        for (int mask = 1; mask < full; mask++)
            for (int last = 0; last < n; last++) {
                if (dp[mask][last] < 0) continue;
                for (int nx = 0; nx < n; nx++) {
                    if (mask >> nx & 1) continue;
                    int nm = mask | 1 << nx, val = dp[mask][last] + ov[last][nx];
                    if (val > dp[nm][nx]) { dp[nm][nx] = val; par[nm][nx] = last; }
                }
            }
        // more overlap = shorter string; recover the order from parents
        int last = max_element(dp[full - 1].begin(), dp[full - 1].end()) - dp[full - 1].begin();
        vector<int> order; int mask = full - 1;
        while (last >= 0) { order.push_back(last); int p = par[mask][last]; mask ^= 1 << last; last = p; }
        reverse(order.begin(), order.end());
        string res = words[order[0]];
        for (int k = 1; k < n; k++) res += words[order[k]].substr(ov[order[k - 1]][order[k]]);
        return res;
    }
};
// ---- tests ----
int bruteLen(vector<string> w) {
    sort(w.begin(), w.end()); int best = INT_MAX;
    do {
        string s = w[0];
        for (size_t k = 1; k < w.size(); k++) {
            int o = 0; for (int L = min(s.size(), w[k].size()); L > 0; L--) if (s.compare(s.size() - L, L, w[k], 0, L) == 0) { o = L; break; }
            s += w[k].substr(o);
        }
        best = min(best, (int)s.size());
    } while (next_permutation(w.begin(), w.end()));
    return best;
}
bool valid(const string& s, vector<string>& w, int len) {
    if ((int)s.size() != len) return false;
    for (auto& x : w) if (s.find(x) == string::npos) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<string> w = {"alex","loves","leetcode"}; if (!valid(Solution().shortestSuperstring(w), w, 17)) { ok = false; cout << "FAIL 943 ex1\n"; } }
    { vector<string> w = {"catg","ctaagt","gcta","ttca","atgcatc"}; if (!valid(Solution().shortestSuperstring(w), w, 16)) { ok = false; cout << "FAIL 943 ex2\n"; } }
    mt19937 rng(15);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 5 + 1; vector<string> w;
        for (int tries = 0; (int)w.size() < n && tries < 200; tries++) {   // generator may give up early
            int L = rng() % 4 + 2; string x; for (int i = 0; i < L; i++) x += char('a' + rng() % 2);
            bool bad = false; for (auto& y : w) if (y.find(x) != string::npos || x.find(y) != string::npos) bad = true;   // no word inside another
            if (!bad) w.push_back(x);
        }
        if (!valid(Solution().shortestSuperstring(w), w, bruteLen(w))) { ok = false; cout << "FAIL 943 brute\n"; }
    }
    if (ok) cout << "OK 943\n";
}
