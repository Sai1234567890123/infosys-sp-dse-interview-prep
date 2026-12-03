// LC 890 Find and Replace Pattern
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool matches(const string& w, const string& p) {
        char fwd[26] = {}, back[26] = {};     // pattern letter -> word letter, and the reverse
        for (size_t i = 0; i < w.size(); i++) {
            int a = p[i] - 'a', b = w[i] - 'a';
            if (!fwd[a] && !back[b]) { fwd[a] = w[i]; back[b] = p[i]; }   // new pair
            else if (fwd[a] != w[i] || back[b] != p[i]) return false;     // breaks the bijection
        }
        return true;
    }
public:
    vector<string> findAndReplacePattern(vector<string>& words, string pattern) {
        vector<string> res;
        for (auto& w : words)
            if (matches(w, pattern)) res.push_back(w);
        return res;
    }
};
// ---- tests ----
vector<int> shape(const string& s) {        // index of first occurrence of each letter
    vector<int> v; for (size_t i = 0; i < s.size(); i++) v.push_back(s.find(s[i])); return v;
}
vector<string> brute(vector<string>& w, string p) {
    vector<string> r; for (auto& s : w) if (shape(s) == shape(p)) r.push_back(s); return r;
}
int main() {
    bool ok = true;
    { vector<string> w{"abc","deq","mee","aqq","dkd","ccc"}; ok &= Solution().findAndReplacePattern(w, "abb") == vector<string>{"mee","aqq"}; }
    { vector<string> w{"a","b","c"}; ok &= Solution().findAndReplacePattern(w, "a") == vector<string>{"a","b","c"}; }
    mt19937 rng(151);
    for (int it = 0; it < 400 && ok; it++) {
        int L = 1 + rng() % 5, n = 1 + rng() % 6; string p(L, 'a'); for (auto& c : p) c = 'a' + rng() % 3;
        vector<string> w(n, string(L, 'a')); for (auto& s : w) for (auto& c : s) c = 'a' + rng() % 3;
        if (Solution().findAndReplacePattern(w, p) != brute(w, p)) { ok = false; cout << "FAIL 890 case\n"; }
    }
    cout << (ok ? "OK 890" : "FAIL 890") << "\n";
}
