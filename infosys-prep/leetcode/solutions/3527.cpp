// LC 3527 Find the Most Common Response
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string findCommonResponse(vector<vector<string>>& responses) {
        unordered_map<string, int> cnt;
        for (auto &day : responses) {
            unordered_set<string> uniq(day.begin(), day.end());   // a response counts once per day
            for (auto &r : uniq) cnt[r]++;
        }
        string best; int bestCnt = 0;
        for (auto &[r, c] : cnt)
            if (c > bestCnt || (c == bestCnt && r < best)) { best = r; bestCnt = c; }   // tie -> smaller string
        return best;
    }
};
// ---- tests ----
string brute(vector<vector<string>> R) {
    set<string> all; for (auto &d : R) for (auto &x : d) all.insert(x);
    string best; int bc = -1;
    for (auto &w : all) {   // ascending order, so strict > keeps the smallest on ties
        int c = 0; for (auto &d : R) if (find(d.begin(), d.end(), w) != d.end()) c++;
        if (c > bc) { bc = c; best = w; }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<string>> r{{"good","ok","good","ok"},{"ok","bad","good","ok","ok"},{"good"},{"bad"}}; ok &= Solution().findCommonResponse(r) == "good"; }
    { vector<vector<string>> r{{"good","ok","good"},{"ok","bad"},{"bad","notsure"},{"great","good"}}; ok &= Solution().findCommonResponse(r) == "bad"; }
    mt19937 rng(3527);
    vector<string> words{"a","b","ab","ba","bb","abc"};
    for (int it = 0; it < 500 && ok; it++) {
        int days = 1 + rng() % 5; vector<vector<string>> r(days);
        for (auto &d : r) { int k = 1 + rng() % 5; for (int i = 0; i < k; i++) d.push_back(words[rng() % words.size()]); }
        if (Solution().findCommonResponse(r) != brute(r)) { ok = false; cout << "FAIL 3527 brute\n"; }
    }
    cout << (ok ? "OK 3527" : "FAIL 3527") << "\n";
}
