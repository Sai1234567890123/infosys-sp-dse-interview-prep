// LC 648 Replace Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct Node { int next[26]; bool end = false; Node() { fill(next, next + 26, -1); } };
    vector<Node> trie;
public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        trie.assign(1, Node());
        for (auto& r : dictionary) {                       // insert every root into a trie
            int cur = 0;
            for (char ch : r) {
                int c = ch - 'a';
                if (trie[cur].next[c] < 0) { trie[cur].next[c] = trie.size(); trie.push_back(Node()); }
                cur = trie[cur].next[c];
            }
            trie[cur].end = true;
        }
        stringstream ss(sentence);
        string word, res;
        while (ss >> word) {
            int cur = 0, cut = -1;
            for (int i = 0; i < (int)word.size(); i++) {   // walk down until the first (shortest) root ends
                cur = trie[cur].next[word[i] - 'a'];
                if (cur < 0) break;
                if (trie[cur].end) { cut = i + 1; break; }
            }
            if (!res.empty()) res += ' ';
            res += (cut > 0) ? word.substr(0, cut) : word;
        }
        return res;
    }
};
// ---- tests ----
string brute(vector<string> d, string s) {
    stringstream ss(s); string w, res;
    while (ss >> w) {
        string best = w;
        for (auto& r : d) if (w.compare(0, r.size(), r) == 0 && r.size() < best.size()) best = r;
        if (!res.empty()) res += ' ';
        res += best;
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<string> d{"cat","bat","rat"}; ok &= Solution().replaceWords(d, "the cattle was rattled by the battery") == "the cat was rat by the bat"; }
    { vector<string> d{"a","b","c"}; ok &= Solution().replaceWords(d, "aadsfasf absbs bbab cadsfafs") == "a a b c"; }
    mt19937 rng(59);
    auto rs = [&](int mx) { string s(1 + rng() % mx, 'a'); for (auto& ch : s) ch = 'a' + rng() % 3; return s; };
    for (int it = 0; it < 400 && ok; it++) {
        int nd = 1 + rng() % 5, nw = 1 + rng() % 6; vector<string> d; string s;
        for (int i = 0; i < nd; i++) d.push_back(rs(3));
        for (int i = 0; i < nw; i++) { if (i) s += ' '; s += rs(5); }
        auto d2 = d;
        if (Solution().replaceWords(d2, s) != brute(d, s)) { ok = false; cout << "FAIL 648 " << s << "\n"; }
    }
    cout << (ok ? "OK 648" : "FAIL 648") << "\n";
}
