// LC 488 Zuma Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // repeatedly remove groups of 3+ equal balls (chain reactions)
    static string shrink(string s) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (int i = 0; i < (int)s.size(); ) {
                int j = i; while (j < (int)s.size() && s[j] == s[i]) j++;
                if (j - i >= 3) { s.erase(i, j - i); changed = true; break; }
                i = j;
            }
        }
        return s;
    }
public:
    int findMinStep(string board, string hand) {
        sort(hand.begin(), hand.end());
        // BFS over (board, remaining hand); each level = one more ball inserted
        queue<pair<string, string>> q;
        set<pair<string, string>> seen;
        q.push({board, hand}); seen.insert({board, hand});
        int steps = 0;
        while (!q.empty()) {
            steps++;
            for (int sz = q.size(); sz > 0; sz--) {
                auto [b, h] = q.front(); q.pop();
                for (int i = 0; i <= (int)b.size(); i++) {
                    for (int j = 0; j < (int)h.size(); j++) {
                        if (j > 0 && h[j] == h[j - 1]) continue;          // same colour already tried
                        char c = h[j];
                        // Only two kinds of insertion can matter:
                        //  - next to a ball of the same colour (insert before it; skip if the left one
                        //    is also c, since that gives the same board)
                        //  - between two equal balls of another colour (splitting the pair)
                        bool sameColour = i < (int)b.size() && b[i] == c && (i == 0 || b[i - 1] != c);
                        bool splitPair = i > 0 && i < (int)b.size() && b[i - 1] == b[i] && b[i] != c;
                        if (!sameColour && !splitPair) continue;
                        string nb = shrink(b.substr(0, i) + c + b.substr(i));
                        if (nb.empty()) return steps;
                        string nh = h.substr(0, j) + h.substr(j + 1);
                        if (seen.insert({nb, nh}).second) q.push({nb, nh});
                    }
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
string shrinkB(string s) { bool ch = true; while (ch) { ch = false; for (int i = 0; i < (int)s.size();) { int j = i; while (j < (int)s.size() && s[j] == s[i]) j++; if (j - i >= 3) { s.erase(i, j - i); ch = true; break; } i = j; } } return s; }
int brute(string board, string hand) {   // BFS trying every colour at every position
    sort(hand.begin(), hand.end()); queue<pair<string,string>> q; set<pair<string,string>> seen; q.push({board, hand}); seen.insert({board, hand}); int st = 0;
    while (!q.empty()) { st++; for (int sz = q.size(); sz > 0; sz--) { auto [b, h] = q.front(); q.pop();
        for (int i = 0; i <= (int)b.size(); i++) for (int j = 0; j < (int)h.size(); j++) {
            string nb = shrinkB(b.substr(0, i) + h[j] + b.substr(i)); if (nb.empty()) return st;
            string nh = h.substr(0, j) + h.substr(j + 1); if (seen.insert({nb, nh}).second) q.push({nb, nh}); } } }
    return -1;
}
int main() {
    bool ok = true;
    vector<string> bs = {"WRRBBW","WWRRBBWW","G"}, hs = {"RB","WRBRW","GGGGG"}; vector<int> out = {-1,2,2};
    for (int i = 0; i < 3; i++) if (Solution().findMinStep(bs[i], hs[i]) != out[i]) { ok = false; cout << "FAIL 488 ex" << i + 1 << "\n"; }
    if (Solution().findMinStep("RRWWRRBBRR", "WB") != 2) { ok = false; cout << "FAIL 488 tricky\n"; }   // needs a split insertion
    mt19937 rng(40);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; string b;
        while ((int)b.size() < n) { char c = "RGB"[rng() % 3]; int L = b.size(); if (L >= 2 && b[L - 1] == c && b[L - 2] == c) continue; b += c; }
        int m = rng() % 4 + 1; string h; for (int i = 0; i < m; i++) h += "RGB"[rng() % 3];
        if (Solution().findMinStep(b, h) != brute(b, h)) { ok = false; cout << "FAIL 488 brute " << b << " " << h << "\n"; }
    }
    if (ok) cout << "OK 488\n";
}
