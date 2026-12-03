// LC 809 Expressive Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool stretchy(const string& s, const string& w) {
        size_t i = 0, j = 0;
        while (i < s.size() && j < w.size()) {
            if (s[i] != w[j]) return false;
            char c = s[i];
            size_t a = i, b = j;
            while (i < s.size() && s[i] == c) i++;   // group length in s
            while (j < w.size() && w[j] == c) j++;   // group length in w
            size_t gs = i - a, gw = j - b;
            // groups must match exactly, or s's group is a valid extension (size >= 3 and longer)
            if (gs != gw && (gs < 3 || gs < gw)) return false;
        }
        return i == s.size() && j == w.size();      // both must be fully consumed
    }
public:
    int expressiveWords(string s, vector<string>& words) {
        int cnt = 0;
        for (auto& w : words) cnt += stretchy(s, w);
        return cnt;
    }
};
// ---- tests ----
// brute: generate every string reachable from w by extensions (bounded by |s|) and look for s
bool reach(const string& w, const string& s) {
    set<string> seen{w}; vector<string> st{w};
    while (!st.empty()) {
        string x = st.back(); st.pop_back(); if (x == s) return true;
        for (size_t i = 0; i < x.size();) { size_t j = i; while (j < x.size() && x[j] == x[i]) j++;
            for (size_t add = 1; x.size() + add <= s.size(); add++) if (j - i + add >= 3) {
                string y = x.substr(0, j) + string(add, x[i]) + x.substr(j);
                if (!seen.count(y)) { seen.insert(y); st.push_back(y); } }
            i = j; }
    }
    return false;
}
int main() {
    bool ok = true;
    { Solution s; vector<string> w = {"hello","hi","helo"}; if (s.expressiveWords("heeellooo", w) != 1) { ok = false; cout << "FAIL 809 ex1\n"; } }
    { Solution s; vector<string> w = {"zzyy","zy","zyy"}; if (s.expressiveWords("zzzzzyyyyy", w) != 3) { ok = false; cout << "FAIL 809 ex2\n"; } }
    mt19937 rng(809);
    for (int it = 0; it < 500 && ok; it++) {
        auto gen = [&](int mx) { string x; int l = rng() % mx + 1; for (int i = 0; i < l; i++) x += char('a' + rng() % 2); return x; };
        string s = gen(7); vector<string> w(5); for (auto& x : w) x = gen(5);
        int e = 0; for (auto& x : w) e += reach(x, s);
        Solution sol; if (sol.expressiveWords(s, w) != e) { ok = false; cout << "FAIL 809 brute\n"; }
    }
    if (ok) cout << "OK 809\n";
}
