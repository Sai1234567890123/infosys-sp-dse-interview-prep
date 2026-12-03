// LC 126 Word Ladder II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        vector<vector<string>> res;
        if (!dict.count(endWord)) return res;
        dict.erase(beginWord);
        // parents[w] = all words one level above w that lead to w on a shortest path
        unordered_map<string, vector<string>> parents;
        vector<string> level = {beginWord};
        bool found = false;
        while (!level.empty() && !found) {
            unordered_map<string, vector<string>> nextPar;     // words discovered in this layer
            for (const string& w : level) {
                string s = w;
                for (size_t i = 0; i < s.size(); i++) {
                    char orig = s[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == orig) continue;
                        s[i] = c;
                        if (dict.count(s)) {
                            nextPar[s].push_back(w);
                            if (s == endWord) found = true;
                        }
                    }
                    s[i] = orig;
                }
            }
            level.clear();
            for (auto& [w, ps] : nextPar) {
                dict.erase(w);                                 // visited: later layers would be longer
                parents[w] = ps;
                level.push_back(w);
            }
        }
        if (!found) return res;
        // backtrack from endWord to beginWord along parent links
        vector<string> path = {endWord};
        function<void(const string&)> dfs = [&](const string& w) {
            if (w == beginWord) {
                res.push_back(vector<string>(path.rbegin(), path.rend()));
                return;
            }
            for (const string& p : parents[w]) {
                path.push_back(p);
                dfs(p);
                path.pop_back();
            }
        };
        dfs(endWord);
        return res;
    }
};
// ---- tests ----
bool adj(const string& a, const string& b) { int d = 0; for (size_t i = 0; i < a.size(); i++) d += a[i] != b[i]; return d == 1; }
vector<vector<string>> brute(string b, string e, vector<string> wl) {
    // iterative deepening over all simple word sequences
    vector<vector<string>> res;
    for (size_t L = 2; L <= wl.size() + 1 && res.empty(); L++) {
        vector<string> path = {b};
        function<void()> go = [&]() {
            if (path.size() == L) { if (path.back() == e) res.push_back(path); return; }
            for (auto& w : wl) if (adj(path.back(), w) && find(path.begin(), path.end(), w) == path.end()) {
                path.push_back(w); go(); path.pop_back();
            }
        };
        go();
    }
    sort(res.begin(), res.end());
    return res;
}
int main() {
    bool ok = true;
    vector<string> w1 = {"hot","dot","dog","lot","log","cog"}, w2 = {"hot","dot","dog","lot","log"};
    auto r1 = Solution().findLadders("hit", "cog", w1); sort(r1.begin(), r1.end());
    vector<vector<string>> e1 = {{"hit","hot","dot","dog","cog"},{"hit","hot","lot","log","cog"}};
    if (r1 != e1) { ok = false; cout << "FAIL 126 ex1\n"; }
    if (!Solution().findLadders("hit", "cog", w2).empty()) { ok = false; cout << "FAIL 126 ex2\n"; }
    mt19937 rng(126);
    for (int t = 0; t < 400 && ok; t++) {
        int len = rng() % 2 + 2, m = rng() % 7 + 1;
        auto rw = [&]() { string s; for (int i = 0; i < len; i++) s += char('a' + rng() % 3); return s; };
        set<string> st; while ((int)st.size() < m) st.insert(rw());
        vector<string> wl(st.begin(), st.end()); shuffle(wl.begin(), wl.end(), rng);
        string b = rw(), e = wl[rng() % wl.size()];
        if (b == e) continue;
        auto r = Solution().findLadders(b, e, wl); sort(r.begin(), r.end());
        if (r != brute(b, e, wl)) { ok = false; cout << "FAIL 126 brute\n"; }
    }
    if (ok) cout << "OK 126\n";
}
