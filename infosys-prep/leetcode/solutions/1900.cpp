// LC 1900 The Earliest and Latest Rounds Where Players Compete
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // memo[n][a][b] = {earliest, latest} when n players remain and the stars stand at positions a < b
    map<tuple<int, int, int>, pair<int, int>> memo;
    pair<int, int> solve(int n, int a, int b) {
        if (a + b == n + 1) return {1, 1};          // they face each other this round
        auto key = make_tuple(n, a, b);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;
        int half = n / 2, lo = INT_MAX, hi = 0;
        // every pair (i, n+1-i) not involving a star can go either way: try all outcomes
        for (int mask = 0; mask < (1 << half); mask++) {
            int na = 1, nb = 1;                       // new positions = 1 + winners standing before them
            for (int i = 1; i <= half; i++) {
                int j = n + 1 - i, w;
                if (i == a || i == b) w = i;          // stars always win
                else if (j == a || j == b) w = j;
                else w = (mask >> (i - 1) & 1) ? i : j;
                if (w < a) na++;
                if (w < b) nb++;
            }
            if (n % 2 == 1) {                         // middle player advances for free
                int mid = (n + 1) / 2;
                if (mid < a) na++;
                if (mid < b) nb++;
            }
            auto [e, l] = solve((n + 1) / 2, na, nb);
            lo = min(lo, e + 1);
            hi = max(hi, l + 1);
        }
        return memo[key] = {lo, hi};
    }
public:
    vector<int> earliestAndLatest(int n, int firstPlayer, int secondPlayer) {
        memo.clear();
        auto [e, l] = solve(n, firstPlayer, secondPlayer);
        return {e, l};
    }
};
// ---- tests ----
// brute: state = exact set of remaining players (bitmask), no position compression
int F, S;
map<int, pair<int, int>> bm;
pair<int, int> brute(int set) {
    auto it = bm.find(set);
    if (it != bm.end()) return it->second;
    vector<int> p;
    for (int i = 0; i < 30; i++) if (set >> i & 1) p.push_back(i);
    int n = p.size();
    for (int i = 0; i < n / 2; i++) if ((p[i] == F && p[n - 1 - i] == S) || (p[i] == S && p[n - 1 - i] == F)) return bm[set] = {1, 1};
    vector<int> freeIdx; int base = 0;
    for (int i = 0; i < n / 2; i++) {
        int x = p[i], y = p[n - 1 - i];
        if (x == F || x == S) base |= 1 << x;
        else if (y == F || y == S) base |= 1 << y;
        else freeIdx.push_back(i);
    }
    if (n % 2) base |= 1 << p[n / 2];
    int lo = INT_MAX, hi = 0;
    for (int m = 0; m < (1 << freeIdx.size()); m++) {
        int ns = base;
        for (size_t t = 0; t < freeIdx.size(); t++) { int i = freeIdx[t]; ns |= 1 << ((m >> t & 1) ? p[i] : p[n - 1 - i]); }
        auto [e, l] = brute(ns);
        lo = min(lo, e + 1); hi = max(hi, l + 1);
    }
    return bm[set] = {lo, hi};
}
int main() {
    bool ok = true;
    auto chk = [&](int n, int f, int s, vector<int> want, const char* tag) {
        auto r = Solution().earliestAndLatest(n, f, s);
        if (r != want) { ok = false; cout << "FAIL 1900 " << tag << " n=" << n << " " << f << "," << s << " got " << r[0] << "," << r[1] << "\n"; }
    };
    chk(11, 2, 4, {3,4}, "ex1");
    chk(5, 1, 5, {1,1}, "ex2");
    for (int n = 2; n <= 12; n++) for (int f = 1; f <= n; f++) for (int s = f + 1; s <= n; s++) {
        F = f - 1; S = s - 1; bm.clear();
        auto [e, l] = brute((1 << n) - 1);
        chk(n, f, s, {e, l}, "brute");
    }
    auto t0 = clock();
    chk(28, 1, 27, Solution().earliestAndLatest(28, 1, 27), "timing");
    for (int f = 1; f <= 28; f++) for (int s = f + 1; s <= 28; s++) Solution().earliestAndLatest(28, f, s);
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 20) { ok = false; cout << "FAIL 1900 slow\n"; }
    cout << (ok ? "OK 1900" : "FAIL 1900") << "\n";
}
