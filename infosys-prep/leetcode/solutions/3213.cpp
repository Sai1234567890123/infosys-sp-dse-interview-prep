// LC 3213 Construct String with Minimum Cost
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumCost(string target, vector<string>& words, vector<int>& costs) {
        int n = target.size();
        const unsigned long long M1 = 1000000007ULL, M2 = 998244353ULL, B = 131;
        auto key = [](unsigned long long h1, unsigned long long h2) { return h1 << 32 | h2; };
        // best[len][hash of word] = cheapest cost of a word with that text (words grouped by length)
        unordered_map<int, unordered_map<unsigned long long, int>> best;
        for (size_t w = 0; w < words.size(); w++) {
            unsigned long long h1 = 0, h2 = 0;
            for (char c : words[w]) { h1 = (h1 * B + c) % M1; h2 = (h2 * B + c) % M2; }
            auto& mp = best[words[w].size()];
            auto k = key(h1, h2);
            auto it = mp.find(k);
            if (it == mp.end() || it->second > costs[w]) mp[k] = costs[w];
        }
        // prefix hashes of target so any substring hash is O(1)
        vector<unsigned long long> p1(n + 1, 0), p2(n + 1, 0), w1(n + 1, 1), w2(n + 1, 1);
        for (int i = 0; i < n; i++) {
            p1[i + 1] = (p1[i] * B + target[i]) % M1; p2[i + 1] = (p2[i] * B + target[i]) % M2;
            w1[i + 1] = w1[i] * B % M1;               w2[i + 1] = w2[i] * B % M2;
        }
        // distinct word lengths: total length <= 5*10^4, so at most ~316 different lengths
        vector<pair<int, unordered_map<unsigned long long, int>*>> lens;
        for (auto& [L, mp] : best) lens.push_back({L, &mp});
        sort(lens.begin(), lens.end());
        const int INF = INT_MAX;
        vector<int> dp(n + 1, INF);             // dp[i] = min cost to build target[0..i)
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (auto& [L, mp] : lens) {
                if (L > i) break;
                if (dp[i - L] == INF) continue;
                unsigned long long h1 = (p1[i] + M1 * M1 - p1[i - L] * w1[L] % M1) % M1;  // hash of target[i-L..i)
                unsigned long long h2 = (p2[i] + M2 * M2 - p2[i - L] * w2[L] % M2) % M2;
                auto it = mp->find(key(h1, h2));
                if (it != mp->end()) dp[i] = min(dp[i], dp[i - L] + it->second);
            }
        }
        return dp[n] == INF ? -1 : dp[n];
    }
};
// ---- tests ----
int brute(const string& t, const vector<string>& w, const vector<int>& c) {
    int n = t.size(); vector<long long> dp(n + 1, LLONG_MAX); dp[0] = 0;
    for (int i = 0; i < n; i++) if (dp[i] != LLONG_MAX)
        for (size_t j = 0; j < w.size(); j++)
            if (t.compare(i, w[j].size(), w[j]) == 0 && i + w[j].size() <= (size_t)n) dp[i + w[j].size()] = min(dp[i + w[j].size()], dp[i] + c[j]);
    return dp[n] == LLONG_MAX ? -1 : dp[n];
}
int main() {
    bool ok = true;
    {
        vector<string> w = {"abdef","abc","d","def","ef"}; vector<int> c = {100,1,1,10,5};
        if (Solution().minimumCost("abcdef", w, c) != 7) { ok = false; cout << "FAIL 3213 ex1\n"; }
    }
    {
        vector<string> w = {"z","zz","zzz"}; vector<int> c = {1,10,100};
        if (Solution().minimumCost("aaaa", w, c) != -1) { ok = false; cout << "FAIL 3213 ex2\n"; }
    }
    mt19937 rng(3);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; string tg(n, 'a'); for (auto& ch : tg) ch = 'a' + rng() % 2;
        int m = rng() % 6 + 1; vector<string> w(m); vector<int> c(m);
        for (int j = 0; j < m; j++) {
            int L = rng() % min(n, 4) + 1;
            if (rng() % 2) { int st = rng() % (n - L + 1); w[j] = tg.substr(st, L); }
            else { w[j] = string(L, 'a'); for (auto& ch : w[j]) ch = 'a' + rng() % 2; }
            c[j] = rng() % 10 + 1;
        }
        if (Solution().minimumCost(tg, w, c) != brute(tg, w, c)) { ok = false; cout << "FAIL 3213 brute\n"; }
    }
    {   // worst case timing: 316 distinct lengths, target of 5*10^4 'a'
        string tg(50000, 'a'); vector<string> w; vector<int> c;
        int tot = 0; for (int L = 1; tot + L <= 50000; L++) { w.push_back(string(L, 'a')); c.push_back(L); tot += L; }
        auto t0 = chrono::steady_clock::now();
        int r = Solution().minimumCost(tg, w, c);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (r != 50000 || ms > 2000) { ok = false; cout << "FAIL 3213 big " << r << " " << ms << "ms\n"; }
    }
    if (ok) cout << "OK 3213\n";
}
