// LC 336 Palindrome Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
    bool isPal(const string& s, int l, int r) {          // s[l..r] inclusive
        while (l < r) if (s[l++] != s[r--]) return false;
        return true;
    }
public:
    vector<vector<int>> palindromePairs(vector<string>& words) {
        unordered_map<string, int> rev;                   // reversed word -> index
        for (int i = 0; i < (int)words.size(); i++) rev[string(words[i].rbegin(), words[i].rend())] = i;
        vector<vector<int>> res;
        for (int i = 0; i < (int)words.size(); i++) {
            const string& w = words[i];
            int m = w.size();
            for (int cut = 0; cut <= m; cut++) {
                // w = A + B. If B is a palindrome and reverse(A) exists: w + rev(A) is a palindrome
                if (isPal(w, cut, m - 1)) {
                    auto it = rev.find(w.substr(0, cut));
                    if (it != rev.end() && it->second != i) res.push_back({i, it->second});
                }
                // If A is a palindrome and reverse(B) exists: rev(B) + w is a palindrome
                // (cut > 0 so the pair with an empty A is not counted twice)
                if (cut > 0 && isPal(w, 0, cut - 1)) {
                    auto it = rev.find(w.substr(cut));
                    if (it != rev.end() && it->second != i) res.push_back({it->second, i});
                }
            }
        }
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<string>& w) {
    vector<vector<int>> r;
    for (int i = 0; i < (int)w.size(); i++) for (int j = 0; j < (int)w.size(); j++) if (i != j) {
        string s = w[i] + w[j]; if (s == string(s.rbegin(), s.rend())) r.push_back({i, j}); }
    return r;
}
bool same(vector<vector<int>> a, vector<vector<int>> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    vector<vector<string>> in = {{"abcd","dcba","lls","s","sssll"},{"bat","tab","cat"},{"a",""}};
    vector<vector<vector<int>>> out = {{{0,1},{1,0},{3,2},{2,4}},{{0,1},{1,0}},{{0,1},{1,0}}};
    for (int i = 0; i < 3; i++) if (!same(Solution().palindromePairs(in[i]), out[i])) { ok = false; cout << "FAIL 336 ex" << i + 1 << "\n"; }
    mt19937 rng(6);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1; set<string> s;
        while ((int)s.size() < n) { int L = rng() % 4; string x; for (int j = 0; j < L; j++) x += char('a' + rng() % 2); s.insert(x); }
        vector<string> w(s.begin(), s.end()); shuffle(w.begin(), w.end(), rng);
        if (!same(Solution().palindromePairs(w), brute(w))) { ok = false; cout << "FAIL 336 brute\n"; }
    }
    if (ok) cout << "OK 336\n";
}
