// LC 140 Word Break II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_set<string> dict;
    unordered_map<int, vector<string>> memo;     // memo[i] = all sentences for suffix s[i..]
    string s;
    vector<string>& solve(int i) {
        if (memo.count(i)) return memo[i];
        vector<string> res;
        if (i == (int)s.size()) res.push_back("");          // empty suffix: one empty sentence
        for (int j = i + 1; j <= (int)s.size() && j - i <= 10; j++) {   // words have length <= 10
            string w = s.substr(i, j - i);
            if (!dict.count(w)) continue;
            for (auto& rest : solve(j))                     // glue word in front of every tail
                res.push_back(rest.empty() ? w : w + " " + rest);
        }
        return memo[i] = res;
    }
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        this->s = s; memo.clear();
        dict = unordered_set<string>(wordDict.begin(), wordDict.end());
        return solve(0);
    }
};
// ---- tests ----
vector<string> brute(string s, vector<string>& d) {
    set<string> D(d.begin(), d.end()); vector<string> res; int n = s.size();
    for (int m = 0; m < (1 << (n - 1)); m++) {     // bit i set = cut after position i
        vector<string> parts; string cur;
        for (int i = 0; i < n; i++) { cur += s[i]; if (i == n - 1 || (m >> i & 1)) { parts.push_back(cur); cur = ""; } }
        bool okk = true; string sen; for (auto& p : parts) { if (!D.count(p)) okk = false; sen += (sen.empty() ? "" : " ") + p; }
        if (okk) res.push_back(sen);
    }
    sort(res.begin(), res.end()); return res;
}
int main() {
    bool ok = true;
    auto run = [&](string s, vector<string> d, vector<string> exp, int id) {
        auto got = Solution().wordBreak(s, d); sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        if (got != exp) { ok = false; cout << "FAIL 140 ex" << id << "\n"; }
    };
    run("catsanddog", {"cat","cats","and","sand","dog"}, {"cats and dog","cat sand dog"}, 1);
    run("pineapplepenapple", {"apple","pen","applepen","pine","pineapple"}, {"pine apple pen apple","pineapple pen apple","pine applepen apple"}, 2);
    run("catsandog", {"cats","dog","sand","and","cat"}, {}, 3);
    mt19937 rng(12);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        set<string> ds; int m = rng() % 6 + 1; while ((int)ds.size() < m) { int L = rng() % 3 + 1; string w; for (int i = 0; i < L; i++) w += char('a' + rng() % 2); ds.insert(w); }
        vector<string> d(ds.begin(), ds.end());
        auto got = Solution().wordBreak(s, d); sort(got.begin(), got.end());
        if (got != brute(s, d)) { ok = false; cout << "FAIL 140 brute\n"; }
    }
    if (ok) cout << "OK 140\n";
}
