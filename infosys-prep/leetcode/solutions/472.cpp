// LC 472 Concatenated Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        // process shorter words first: a word can only be built from strictly shorter words
        vector<string> ws = words;
        sort(ws.begin(), ws.end(), [](const string& a, const string& b) { return a.size() < b.size(); });
        unordered_set<string> dict;
        vector<string> res;
        for (const string& w : ws) {
            int L = w.size();
            if (!dict.empty()) {
                vector<char> can(L + 1, 0);           // can[i]: w[0..i-1] splits into dictionary words
                can[0] = 1;
                for (int i = 1; i <= L; i++)
                    for (int j = max(0, i - 30); j < i && !can[i]; j++)   // pieces are at most 30 long
                        if (can[j] && dict.count(w.substr(j, i - j))) can[i] = 1;
                if (can[L]) res.push_back(w);         // pieces are shorter, so at least two of them
            }
            dict.insert(w);
        }
        return res;
    }
};
// ---- tests ----
bool canSplit(const string& w, const set<string>& d, size_t i, int parts) {
    if (i == w.size()) return parts >= 2;
    for (size_t j = i + 1; j <= w.size(); j++) if (d.count(w.substr(i, j - i)) && canSplit(w, d, j, parts + 1)) return true;
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<string> w, vector<string> exp) {
        auto r = Solution().findAllConcatenatedWordsInADict(w); sort(r.begin(), r.end()); sort(exp.begin(), exp.end()); return r == exp; };
    ok &= chk({"cat","cats","catsdogcats","dog","dogcatsdog","hippopotamuses","rat","ratcatdogcat"}, {"catsdogcats","dogcatsdog","ratcatdogcat"});
    ok &= chk({"cat","dog","catdog"}, {"catdog"});
    mt19937 rng(101);
    for (int it = 0; it < 300 && ok; it++) {
        set<string> s; int m = 1 + rng() % 8;
        while ((int)s.size() < m) { int L = 1 + rng() % 5; string w(L, 'a'); for (auto& c : w) c = 'a' + rng() % 2; s.insert(w); }
        vector<string> w(s.begin(), s.end()), exp;
        for (auto& x : w) if (canSplit(x, s, 0, 0)) exp.push_back(x);
        if (!chk(w, exp)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 472" : "FAIL 472") << "\n";
}
