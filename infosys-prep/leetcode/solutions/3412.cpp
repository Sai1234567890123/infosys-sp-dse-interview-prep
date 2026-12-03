// LC 3412 Find Mirror Score of a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long calculateScore(string s) {
        vector<vector<int>> st(26);          // unmarked indices of each letter, latest on top
        long long score = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a', m = 25 - c;  // mirror letter
            if (!st[m].empty()) {            // closest unmarked mirror to the left
                score += i - st[m].back();
                st[m].pop_back();            // both get marked (i is simply never pushed)
            } else {
                st[c].push_back(i);
            }
        }
        return score;
    }
};
// ---- tests ----
long long brute(string s) {
    int n = s.size(); vector<int> mk(n); long long sc = 0;
    for (int i = 0; i < n; i++) for (int j = i - 1; j >= 0; j--) if (!mk[j] && s[j] - 'a' == 25 - (s[i] - 'a')) { mk[i] = mk[j] = 1; sc += i - j; break; }
    return sc;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.calculateScore("aczzx") == 5;
    ok &= sol.calculateScore("abcdef") == 0;
    mt19937 rng(3412); string al = "abmnyz";
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 15 + 1; string s; for (int i = 0; i < n; i++) s += al[rng() % 6];
        if (sol.calculateScore(s) != brute(s)) ok = false;
    }
    puts(ok ? "OK 3412" : "FAIL 3412");
}
