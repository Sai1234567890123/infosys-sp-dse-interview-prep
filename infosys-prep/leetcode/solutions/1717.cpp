// LC 1717 Maximum Score From Removing Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // remove every occurrence of the pair (p, q) using a stack; returns points, s keeps the leftovers
    int removePair(string &s, char p, char q, int pts) {
        string st; int score = 0;
        for (char c : s) {
            if (c == q && !st.empty() && st.back() == p) { st.pop_back(); score += pts; }
            else st.push_back(c);
        }
        s = st;
        return score;
    }
public:
    int maximumGain(string s, int x, int y) {
        // greedily take the more valuable pair first, then the other one from what is left
        if (x >= y) return removePair(s, 'a', 'b', x) + removePair(s, 'b', 'a', y);
        return removePair(s, 'b', 'a', y) + removePair(s, 'a', 'b', x);
    }
};
// ---- tests ----
map<string, int> memo; int X, Y;
int brute(const string &s) {
    auto it = memo.find(s); if (it != memo.end()) return it->second;
    int best = 0;
    for (size_t i = 0; i + 1 < s.size(); i++) {
        if (s[i] == 'a' && s[i + 1] == 'b') best = max(best, X + brute(s.substr(0, i) + s.substr(i + 2)));
        if (s[i] == 'b' && s[i + 1] == 'a') best = max(best, Y + brute(s.substr(0, i) + s.substr(i + 2)));
    }
    return memo[s] = best;
}
int main() {
    bool ok = true; Solution s;
    if (s.maximumGain("cdbcbbaaabab", 4, 5) != 19) ok = false;
    if (s.maximumGain("aabbaaxybbaabb", 5, 4) != 20) ok = false;
    mt19937 rng(4);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 11 + 1; string str(n, 'a'); for (auto &c : str) c = "abbac"[rng() % 5];
        X = rng() % 10 + 1; Y = rng() % 10 + 1; memo.clear();
        if (s.maximumGain(str, X, Y) != brute(str)) { ok = false; cout << str << endl; }
    }
    puts(ok ? "OK 1717" : "FAIL 1717");
}
