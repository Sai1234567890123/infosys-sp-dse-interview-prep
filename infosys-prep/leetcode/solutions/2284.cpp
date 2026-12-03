// LC 2284 Sender With Largest Word Count
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestWordCount(vector<string>& messages, vector<string>& senders) {
        unordered_map<string, int> cnt;
        for (int i = 0; i < (int)messages.size(); i++) {
            // words are separated by single spaces: words = spaces + 1
            int words = count(messages[i].begin(), messages[i].end(), ' ') + 1;
            cnt[senders[i]] += words;
        }
        string best; int bestCnt = -1;
        for (auto &[name, c] : cnt)
            if (c > bestCnt || (c == bestCnt && name > best)) { best = name; bestCnt = c; }
        return best;
    }
};
// ---- tests ----
string brute(vector<string> m, vector<string> s) {
    map<string, int> cnt;
    for (int i = 0; i < (int)m.size(); i++) { stringstream ss(m[i]); string w; while (ss >> w) cnt[s[i]]++; }
    string best; int bc = -1;
    for (auto &[k, v] : cnt) if (v >= bc) { bc = v; best = k; }   // map iterates ascending, so >= keeps the largest name
    return best;
}
int main() {
    bool ok = true;
    { vector<string> m{"Hello userTwooo","Hi userThree","Wonderful day Alice","Nice day userThree"}, s{"Alice","userTwo","userThree","Alice"};
      ok &= Solution().largestWordCount(m, s) == "Alice"; }
    { vector<string> m{"How is leetcode for everyone","Leetcode is useful for practice"}, s{"Bob","Charlie"};
      ok &= Solution().largestWordCount(m, s) == "Charlie"; }
    mt19937 rng(2284);
    vector<string> names{"a","b","B","ab","Ab","abc"};
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<string> m(n), s(n);
        for (int i = 0; i < n; i++) {
            int w = 1 + rng() % 4; string t;
            for (int j = 0; j < w; j++) { if (j) t += ' '; t += string(1 + rng() % 3, 'x'); }
            m[i] = t; s[i] = names[rng() % names.size()];
        }
        if (Solution().largestWordCount(m, s) != brute(m, s)) { ok = false; cout << "FAIL 2284 brute\n"; }
    }
    cout << (ok ? "OK 2284" : "FAIL 2284") << "\n";
}
