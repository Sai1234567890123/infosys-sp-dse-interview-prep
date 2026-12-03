// LC 3441 Minimum Cost Good Caption
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string minCostGoodCaption(string caption) {
        int n = caption.size();
        if (n < 3) return "";
        const int INF = INT_MAX / 2;
        // State before position i: the current run has letter c and length cnt (1, 2, or 3 = "3 or more").
        // best[i][c][cnt] = min cost to fill positions i..n-1 from that state (changing a letter
        // from x to y costs |x - y| single steps).
        auto idx = [](int i, int c, int cnt) { return (i * 26 + c) * 3 + (cnt - 1); };
        vector<int> best((size_t)(n + 1) * 26 * 3, INF);
        for (int c = 0; c < 26; c++) best[idx(n, c, 3)] = 0;          // finished: last run must be >= 3
        for (int i = n - 1; i >= 1; i--) {
            int s = caption[i] - 'a';
            // cheapest "start a new run with letter d at i": keep the two smallest (value, letter)
            int m1 = INF, d1 = -1, m2 = INF;
            for (int d = 0; d < 26; d++) {
                int v = abs(s - d) + best[idx(i + 1, d, 1)];
                if (v < m1) { m2 = m1; m1 = v; d1 = d; } else if (v < m2) m2 = v;
            }
            for (int c = 0; c < 26; c++)
                for (int cnt = 1; cnt <= 3; cnt++) {
                    int v = abs(s - c) + best[idx(i + 1, c, min(cnt + 1, 3))];   // extend the run
                    if (cnt == 3) v = min(v, c == d1 ? m2 : m1);                 // or switch letter
                    best[idx(i, c, cnt)] = v;
                }
        }
        // rebuild left to right, always taking the smallest letter that keeps the cost optimal
        auto costFrom = [&](int i, int c, int cnt, int d) {   // cost of writing letter d at i from state (c,cnt)
            if (d == c) return abs(caption[i] - 'a' - d) + best[idx(i + 1, c, min(cnt + 1, 3))];
            if (cnt < 3) return INF;                           // previous run too short to end here
            return abs(caption[i] - 'a' - d) + best[idx(i + 1, d, 1)];
        };
        string res(n, 'a');
        int total = INF, c = 0;
        for (int d = 0; d < 26; d++) {                         // position 0 starts the first run
            int v = abs(caption[0] - 'a' - d) + best[idx(1, d, 1)];
            if (v < total) { total = v; c = d; }
        }
        res[0] = 'a' + c;
        int cnt = 1, need = total - abs(caption[0] - 'a' - c);
        for (int i = 1; i < n; i++) {
            for (int d = 0; d < 26; d++) {
                int v = costFrom(i, c, cnt, d);
                if (v == need) {
                    need -= abs(caption[i] - 'a' - d);
                    cnt = (d == c) ? min(cnt + 1, 3) : 1;
                    c = d;
                    break;
                }
            }
            res[i] = 'a' + c;
        }
        return res;
    }
};
// ---- tests ----
string brute(const string& s) {   // try every target string over the letter range of s
    int n = s.size(); char lo = *min_element(s.begin(), s.end()), hi = *max_element(s.begin(), s.end());
    int K = hi - lo + 1; long long total = 1; for (int i = 0; i < n; i++) total *= K;
    string bestS = ""; int bestC = INT_MAX;
    for (long long code = 0; code < total; code++) {
        string t(n, 'a'); long long x = code;
        for (int i = n - 1; i >= 0; i--) { t[i] = lo + x % K; x /= K; }
        bool good = true;
        for (int i = 0; i < n && good;) { int j = i; while (j < n && t[j] == t[i]) j++; if (j - i < 3) good = false; i = j; }
        if (!good) continue;
        int c = 0; for (int i = 0; i < n; i++) c += abs(t[i] - s[i]);
        if (c < bestC || (c == bestC && t < bestS)) { bestC = c; bestS = t; }
    }
    return bestS;
}
int main() {
    bool ok = true;
    ok &= Solution().minCostGoodCaption("cdcd") == "cccc";
    ok &= Solution().minCostGoodCaption("aca") == "aaa";
    ok &= Solution().minCostGoodCaption("bc") == "";
    mt19937 rng(89);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8, K = 1 + rng() % 4; char base = 'a' + rng() % (27 - K); string s;
        for (int i = 0; i < n; i++) s += base + rng() % K;
        if (Solution().minCostGoodCaption(s) != brute(s)) { ok = false; cout << "mismatch " << s << " " << Solution().minCostGoodCaption(s) << " " << brute(s) << "\n"; }
    }
    { string s; for (int i = 0; i < 50000; i++) s += 'a' + rng() % 26; ok &= Solution().minCostGoodCaption(s).size() == 50000; }
    cout << (ok ? "OK 3441" : "FAIL 3441") << "\n";
}
