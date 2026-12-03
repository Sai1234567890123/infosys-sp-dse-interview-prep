// LC 966 Vowel Spellchecker
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static string lower(string w) { for (char& c : w) c = tolower(c); return w; }
    static string devowel(string w) {           // lowercase, every vowel -> '*'
        w = lower(w);
        for (char& c : w) if (string("aeiou").find(c) != string::npos) c = '*';
        return w;
    }
public:
    vector<string> spellchecker(vector<string>& wordlist, vector<string>& queries) {
        unordered_set<string> exact(wordlist.begin(), wordlist.end());
        unordered_map<string, string> byCase, byVowel;   // keep the FIRST word for each key
        for (auto& w : wordlist) {
            byCase.emplace(lower(w), w);                 // emplace does not overwrite
            byVowel.emplace(devowel(w), w);
        }
        vector<string> res;
        for (auto& q : queries) {
            if (exact.count(q)) { res.push_back(q); continue; }            // rule 1: exact
            auto it = byCase.find(lower(q));
            if (it != byCase.end()) { res.push_back(it->second); continue; } // rule 2: case
            auto jt = byVowel.find(devowel(q));
            res.push_back(jt != byVowel.end() ? jt->second : "");          // rule 3: vowels
        }
        return res;
    }
};
// ---- tests ----
vector<string> brute(vector<string>& wl, vector<string>& qs) {   // apply the rules literally
    auto low = [](string w) { for (char& c : w) c = tolower(c); return w; };
    auto isv = [](char c) { c = tolower(c); return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };
    vector<string> r;
    for (auto& q : qs) {
        string ans; bool done = false;
        for (auto& w : wl) if (w == q) { ans = w; done = true; break; }
        if (!done) for (auto& w : wl) if (low(w) == low(q)) { ans = w; done = true; break; }
        if (!done) for (auto& w : wl) {
            if (w.size() != q.size()) continue;
            bool f = true;
            for (size_t i = 0; i < w.size(); i++) { if (isv(w[i]) && isv(q[i])) continue; if (tolower(w[i]) != tolower(q[i])) f = false; }
            if (f) { ans = w; break; } }
        r.push_back(ans);
    }
    return r;
}
int main() {
    bool ok = true;
    { Solution s; vector<string> w = {"KiTe","kite","hare","Hare"}, q = {"kite","Kite","KiTe","Hare","HARE","Hear","hear","keti","keet","keto"};
      if (s.spellchecker(w, q) != vector<string>{"kite","KiTe","KiTe","Hare","hare","","","KiTe","","KiTe"}) { ok = false; cout << "FAIL 966 ex1\n"; } }
    { Solution s; vector<string> w = {"yellow"}, q = {"YellOw"}; if (s.spellchecker(w, q) != vector<string>{"yellow"}) { ok = false; cout << "FAIL 966 ex2\n"; } }
    mt19937 rng(966); string al = "abeAEBio";
    for (int it = 0; it < 500 && ok; it++) {
        auto gen = [&]() { string x; int l = rng() % 3 + 1; for (int i = 0; i < l; i++) x += al[rng() % al.size()]; return x; };
        vector<string> w(rng() % 6 + 1), q(rng() % 6 + 1); for (auto& x : w) x = gen(); for (auto& x : q) x = gen();
        Solution s; if (s.spellchecker(w, q) != brute(w, q)) { ok = false; cout << "FAIL 966 brute\n"; }
    }
    if (ok) cout << "OK 966\n";
}
