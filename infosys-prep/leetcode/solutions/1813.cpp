// LC 1813 Sentence Similarity III
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<string> split(const string& s) {
        vector<string> w; string cur; stringstream ss(s);
        while (ss >> cur) w.push_back(cur);
        return w;
    }
public:
    bool areSentencesSimilar(string sentence1, string sentence2) {
        vector<string> a = split(sentence1), b = split(sentence2);
        if (a.size() > b.size()) swap(a, b);        // a is the shorter sentence
        int n = a.size(), m = b.size(), i = 0, j = 0;
        while (i < n && a[i] == b[i]) i++;           // common prefix of words
        while (j < n - i && a[n - 1 - j] == b[m - 1 - j]) j++;   // common suffix, not overlapping the prefix
        return i + j == n;                           // the shorter one = prefix + suffix of the longer
    }
};
// ---- tests ----
bool brute(string s1, string s2) {   // delete every contiguous block of words from the longer one
    auto sp = [](const string& s) { vector<string> w; string c; stringstream ss(s); while (ss >> c) w.push_back(c); return w; };
    auto a = sp(s1), b = sp(s2); if (a.size() > b.size()) swap(a, b);
    int m = b.size();
    for (int i = 0; i <= m; i++) for (int j = i; j <= m; j++) {
        vector<string> t(b.begin(), b.begin() + i); t.insert(t.end(), b.begin() + j, b.end());
        if (t == a) return true; }
    return false;
}
int main() {
    bool ok = true;
    vector<tuple<string, string, bool>> ex = {{"My name is Haley", "My Haley", true}, {"of", "A lot of words", false}, {"Eating right now", "Eating", true}};
    for (auto& [a, b, e] : ex) { Solution s; if (s.areSentencesSimilar(a, b) != e) { ok = false; cout << "FAIL 1813 example\n"; } }
    mt19937 rng(1813); vector<string> voc = {"a", "b", "A", "bb"};
    for (int it = 0; it < 500 && ok; it++) {
        auto gen = [&]() { string x; int l = rng() % 5 + 1; for (int i = 0; i < l; i++) { if (i) x += ' '; x += voc[rng() % voc.size()]; } return x; };
        string a = gen(), b = gen();
        Solution s; if (s.areSentencesSimilar(a, b) != brute(a, b)) { ok = false; cout << "FAIL 1813 brute\n"; }
    }
    if (ok) cout << "OK 1813\n";
}
