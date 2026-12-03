// LC 1061 Lexicographically Smallest Equivalent String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestEquivalentString(string s1, string s2, string baseStr) {
        // DSU over the 26 letters where the root of every group is its smallest letter
        vector<int> par(26);
        iota(par.begin(), par.end(), 0);
        function<int(int)> find = [&](int x) { return par[x] == x ? x : par[x] = find(par[x]); };
        for (size_t i = 0; i < s1.size(); i++) {
            int a = find(s1[i] - 'a'), b = find(s2[i] - 'a');
            if (a == b) continue;
            if (a < b) par[b] = a; else par[a] = b;    // smaller letter becomes the root
        }
        for (char& c : baseStr) c = 'a' + find(c - 'a');
        return baseStr;
    }
};
// ---- tests ----
string brute(string s1, string s2, string b) { // closure by Floyd-Warshall on a 26x26 relation
    bool r[26][26] = {};
    for (int i = 0; i < 26; i++) r[i][i] = true;
    for (size_t i = 0; i < s1.size(); i++) r[s1[i] - 'a'][s2[i] - 'a'] = r[s2[i] - 'a'][s1[i] - 'a'] = true;
    for (int k = 0; k < 26; k++) for (int i = 0; i < 26; i++) for (int j = 0; j < 26; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
    for (char& c : b) for (int j = 0; j < 26; j++) if (r[c - 'a'][j]) { c = 'a' + j; break; }
    return b;
}
int main() {
    bool ok = true;
    vector<array<string, 4>> ex = {{"parker","morris","parser","makkek"},{"hello","world","hold","hdld"},{"leetcode","programs","sourcecode","aauaaaaada"}};
    for (int i = 0; i < 3; i++) if (Solution().smallestEquivalentString(ex[i][0], ex[i][1], ex[i][2]) != ex[i][3]) { ok = false; cout << "FAIL 1061 ex" << i + 1 << "\n"; }
    mt19937 rng(27);
    for (int t = 0; t < 300 && ok; t++) {
        int L = rng() % 8 + 1, B = rng() % 8 + 1; string a(L, 'a'), b(L, 'a'), c(B, 'a');
        for (auto* str : {&a, &b, &c})
            for (auto& x : *str) x = 'a' + rng() % 10;
        if (Solution().smallestEquivalentString(a, b, c) != brute(a, b, c)) { ok = false; cout << "FAIL 1061 brute\n"; }
    }
    if (ok) cout << "OK 1061\n";
}
