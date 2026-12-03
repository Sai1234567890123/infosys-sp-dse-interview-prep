// LC 2901 Longest Unequal Adjacent Groups Subsequence II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool hamOne(const string& a, const string& b) {   // same length and exactly one differing position
        if (a.size() != b.size()) return false;
        int d = 0;
        for (size_t i = 0; i < a.size(); i++) d += a[i] != b[i];
        return d == 1;
    }
public:
    vector<string> getWordsInLongestSubsequence(vector<string>& words, vector<int>& groups) {
        int n = words.size();
        vector<int> len(n, 1), par(n, -1);   // LIS-style: longest valid chain ending at i
        int bestEnd = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++)
                if (groups[j] != groups[i] && len[j] + 1 > len[i] && hamOne(words[j], words[i])) {
                    len[i] = len[j] + 1; par[i] = j;
                }
            if (len[i] > len[bestEnd]) bestEnd = i;
        }
        vector<string> res;
        for (int i = bestEnd; i != -1; i = par[i]) res.push_back(words[i]);   // follow parents back
        reverse(res.begin(), res.end());
        return res;
    }
};
// ---- tests ----
bool hamOneT(const string& a, const string& b) { if (a.size() != b.size()) return false; int d = 0; for (size_t i = 0; i < a.size(); i++) d += a[i] != b[i]; return d == 1; }
int bruteLen(const vector<string>& w, const vector<int>& g) {
    int n = w.size(), best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int last = -1, cnt = 0; bool okk = true;
        for (int i = 0; i < n && okk; i++) if (mask >> i & 1) {
            if (last >= 0 && (g[last] == g[i] || !hamOneT(w[last], w[i]))) okk = false;
            last = i; cnt++;
        }
        if (okk) best = max(best, cnt);
    }
    return best;
}
bool valid(const vector<string>& w, const vector<int>& g, const vector<string>& r, int len) {
    if ((int)r.size() != len) return false;
    int k = 0, last = -1;   // match r as a subsequence of indices (words are distinct)
    for (int i = 0; i < (int)w.size() && k < (int)r.size(); i++) if (w[i] == r[k]) {
        if (last >= 0 && (g[last] == g[i] || !hamOneT(w[last], w[i]))) return false;
        last = i; k++;
    }
    return k == (int)r.size();
}
int main() {
    bool ok = true;
    { vector<string> w{"bab","dab","cab"}; vector<int> g{1,2,2}; ok &= valid(w, g, Solution().getWordsInLongestSubsequence(w, g), 2); }
    { vector<string> w{"a","b","c","d"}; vector<int> g{1,2,3,4}; ok &= Solution().getWordsInLongestSubsequence(w, g) == vector<string>{"a","b","c","d"}; }
    if (!ok) { cout << "FAIL 2901 examples\n"; return 0; }
    mt19937 rng(59);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10; set<string> s;
        while ((int)s.size() < n) { int L = 1 + rng() % 2; string t(L, 'a'); for (auto& c : t) c = 'a' + rng() % 3; s.insert(t); if (s.size() >= 12) break; }
        vector<string> w(s.begin(), s.end()); shuffle(w.begin(), w.end(), rng); n = w.size();
        vector<int> g(n); for (auto& x : g) x = 1 + rng() % n;
        if (!valid(w, g, Solution().getWordsInLongestSubsequence(w, g), bruteLen(w, g))) { ok = false; break; }
    }
    cout << (ok ? "OK 2901" : "FAIL 2901 brute") << "\n";
}
