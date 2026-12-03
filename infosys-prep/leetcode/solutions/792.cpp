// LC 792 Number of Matching Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numMatchingSubseq(string s, vector<string>& words) {
        // waiting[c] = words (index, next position) whose next needed letter is c
        vector<vector<pair<int,int>>> waiting(26);
        for (int i = 0; i < (int)words.size(); i++) waiting[words[i][0] - 'a'].push_back({i, 0});
        int matched = 0;
        for (char c : s) {
            auto bucket = move(waiting[c - 'a']);       // every word waiting for c advances by one
            waiting[c - 'a'].clear();
            for (auto [w, p] : bucket) {
                if (++p == (int)words[w].size()) matched++;              // fully matched
                else waiting[words[w][p] - 'a'].push_back({w, p});       // wait for its next letter
            }
        }
        return matched;
    }
};
// ---- tests ----
int brute(const string& s, const vector<string>& w) {
    int c = 0;
    for (auto& x : w) { size_t j = 0; for (char ch : s) if (j < x.size() && ch == x[j]) j++; c += j == x.size(); }
    return c;
}
int main() {
    bool ok = true;
    { vector<string> w{"a","bb","acd","ace"}; ok &= Solution().numMatchingSubseq("abcde", w) == 3; }
    { vector<string> w{"ahjpjau","ja","ahbwzgqnuk","tnmlanowax"}; ok &= Solution().numMatchingSubseq("dsahjpjauf", w) == 2; }
    mt19937 rng(137);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        int m = 1 + rng() % 6; vector<string> w(m);
        for (auto &x : w) { int L = 1 + rng() % 5; for (int i = 0; i < L; i++) x += char('a' + rng() % 3); }
        if (Solution().numMatchingSubseq(s, w) != brute(s, w)) ok = false;
    }
    cout << (ok ? "OK 792" : "FAIL 792") << "\n";
}
