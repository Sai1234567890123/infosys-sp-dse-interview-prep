// LC 1268 Search Suggestions System
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());       // words with a common prefix become a contiguous block
        vector<vector<string>> res;
        string prefix;
        auto lo = products.begin();
        for (char c : searchWord) {
            prefix += c;
            lo = lower_bound(lo, products.end(), prefix);   // first word >= prefix; block can only move right
            vector<string> cur;
            for (auto it = lo; it != products.end() && cur.size() < 3; ++it) {
                if (it->compare(0, prefix.size(), prefix) != 0) break;   // left the prefix block
                cur.push_back(*it);
            }
            res.push_back(cur);
        }
        return res;
    }
};
// ---- tests ----
vector<vector<string>> brute(vector<string> p, const string& w) {
    vector<vector<string>> r;
    for (int i = 1; i <= (int)w.size(); i++) {
        string pre = w.substr(0, i); vector<string> m;
        for (auto& s : p) if (s.size() >= pre.size() && s.substr(0, i) == pre) m.push_back(s);
        sort(m.begin(), m.end()); if (m.size() > 3) m.resize(3); r.push_back(m);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<string> p{"mobile","mouse","moneypot","monitor","mousepad"};
      vector<vector<string>> e{{"mobile","moneypot","monitor"},{"mobile","moneypot","monitor"},{"mouse","mousepad"},{"mouse","mousepad"},{"mouse","mousepad"}};
      ok &= Solution().suggestedProducts(p, "mouse") == e; }
    { vector<string> p{"havana"}; vector<vector<string>> e(6, vector<string>{"havana"}); ok &= Solution().suggestedProducts(p, "havana") == e; }
    mt19937 rng(32);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; set<string> st;
        while ((int)st.size() < n) { int L = 1 + rng() % 4; string s(L, 'a'); for (auto& c : s) c = 'a' + rng() % 3; st.insert(s); }
        vector<string> p(st.begin(), st.end()); shuffle(p.begin(), p.end(), rng);
        int L = 1 + rng() % 4; string w(L, 'a'); for (auto& c : w) c = 'a' + rng() % 3;
        if (Solution().suggestedProducts(p, w) != brute(p, w)) ok = false;
    }
    cout << (ok ? "OK 1268" : "FAIL 1268") << "\n";
}
