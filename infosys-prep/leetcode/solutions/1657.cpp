// LC 1657 Determine if Two Strings Are Close
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool closeStrings(string word1, string word2) {
        if (word1.size() != word2.size()) return false;
        vector<int> f1(26, 0), f2(26, 0);
        for (char c : word1) f1[c - 'a']++;
        for (char c : word2) f2[c - 'a']++;
        for (int i = 0; i < 26; i++)                     // operations never create a new letter
            if ((f1[i] > 0) != (f2[i] > 0)) return false;
        sort(f1.begin(), f1.end());                      // op 2 permutes the counts among present letters
        sort(f2.begin(), f2.end());
        return f1 == f2;
    }
};
// ---- tests ----
bool brute(const string& a, const string& b) { // BFS over strings using both operations
    if (a.size() != b.size()) return false;
    set<string> seen = {a}; queue<string> q; q.push(a);
    while (!q.empty()) { string s = q.front(); q.pop(); if (s == b) return true;
        vector<string> nx;
        for (size_t i = 0; i < s.size(); i++) for (size_t j = i + 1; j < s.size(); j++) { string t = s; swap(t[i], t[j]); nx.push_back(t); }
        for (char x = 'a'; x <= 'c'; x++) for (char y = x + 1; y <= 'c'; y++) {
            if (s.find(x) == string::npos || s.find(y) == string::npos) continue;
            string t = s; for (char& c : t) c = c == x ? y : (c == y ? x : c); nx.push_back(t); }
        for (auto& t : nx) if (!seen.count(t)) { seen.insert(t); q.push(t); } }
    return false;
}
int main() {
    bool ok = true;
    vector<string> a = {"abc","a","cabbba"}, b = {"bca","aa","abbccc"}; vector<bool> out = {true,false,true};
    for (int i = 0; i < 3; i++) if (Solution().closeStrings(a[i], b[i]) != out[i]) { ok = false; cout << "FAIL 1657 ex" << i + 1 << "\n"; }
    mt19937 rng(32);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 5 + 1, m = rng() % 3 ? n : rng() % 5 + 1; string s, t;
        for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        for (int i = 0; i < m; i++) t += char('a' + rng() % 3);
        if (Solution().closeStrings(s, t) != brute(s, t)) { ok = false; cout << "FAIL 1657 brute\n"; }
    }
    if (ok) cout << "OK 1657\n";
}
