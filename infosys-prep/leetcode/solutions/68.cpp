// LC 68 Text Justification
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string> res;
        int n = words.size(), i = 0;
        while (i < n) {
            // greedily take words [i, j) while they fit with at least one space between them
            int j = i, letters = 0;
            while (j < n && letters + (int)words[j].size() + (j - i) <= maxWidth) letters += words[j++].size();
            int gaps = j - i - 1;
            string line;
            if (j == n || gaps == 0) {                         // last line or a single word: left-justify
                for (int k = i; k < j; k++) { if (k > i) line += ' '; line += words[k]; }
                line += string(maxWidth - line.size(), ' ');
            } else {
                int spaces = maxWidth - letters;
                int each = spaces / gaps, extra = spaces % gaps;   // the first 'extra' gaps get one more
                for (int k = i; k < j; k++) {
                    line += words[k];
                    if (k < j - 1) line += string(each + (k - i < extra ? 1 : 0), ' ');
                }
            }
            res.push_back(line);
            i = j;
        }
        return res;
    }
};
// ---- tests ----
vector<string> ref(vector<string>& w, int W) {   // independent: build lines, then add spaces one by one to the leftmost smallest gap
    vector<vector<string>> lines; vector<string> cur; int len = -1;
    for (auto &x : w) { if (len + 1 + (int)x.size() > W) { lines.push_back(cur); cur.clear(); len = -1; } cur.push_back(x); len += 1 + x.size(); }
    lines.push_back(cur);
    vector<string> out;
    for (size_t li = 0; li < lines.size(); li++) {
        auto &L = lines[li]; int g = L.size() - 1; vector<int> sp(max(g, 0), 1);
        int used = 0; for (auto &x : L) used += x.size(); used += g;
        string s;
        if (li + 1 < lines.size() && g > 0) {
            while (used < W) { int best = 0; for (int k = 1; k < g; k++) if (sp[k] < sp[best]) best = k; sp[best]++; used++; }
            for (int k = 0; k <= g; k++) { s += L[k]; if (k < g) s += string(sp[k], ' '); }
        } else { for (int k = 0; k <= g; k++) { if (k) s += ' '; s += L[k]; } s += string(W - s.size(), ' '); }
        out.push_back(s);
    }
    return out;
}
int main() {
    bool ok = true;
    { vector<string> w{"This","is","an","example","of","text","justification."};
      ok &= Solution().fullJustify(w, 16) == vector<string>({"This    is    an", "example  of text", "justification.  "}); }
    { vector<string> w{"What","must","be","acknowledgment","shall","be"};
      ok &= Solution().fullJustify(w, 16) == vector<string>({"What   must   be", "acknowledgment  ", "shall be        "}); }
    { vector<string> w{"Science","is","what","we","understand","well","enough","to","explain","to","a","computer.","Art","is","everything","else","we","do"};
      ok &= Solution().fullJustify(w, 20) == vector<string>({"Science  is  what we", "understand      well", "enough to explain to", "a  computer.  Art is", "everything  else  we", "do                  "}); }
    mt19937 rng(25);
    for (int it = 0; it < 400 && ok; it++) {
        int W = 1 + rng() % 15, n = 1 + rng() % 10; vector<string> w(n);
        for (auto &x : w) { int l = 1 + rng() % W; x = string(l, 'a' + rng() % 26); }
        if (Solution().fullJustify(w, W) != ref(w, W)) ok = false;
    }
    cout << (ok ? "OK 68" : "FAIL 68") << "\n";
}
