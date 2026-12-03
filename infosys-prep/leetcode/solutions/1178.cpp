// LC 1178 Number of Valid Words for Each Puzzle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findNumOfValidWords(vector<string>& words, vector<string>& puzzles) {
        unordered_map<int, int> freq;                   // letter-set mask of a word -> how many words
        for (auto& w : words) {
            int m = 0;
            for (char c : w) m |= 1 << (c - 'a');
            if (__builtin_popcount(m) <= 7) freq[m]++;  // more than 7 letters can never fit a puzzle
        }
        vector<int> ans;
        for (auto& p : puzzles) {
            int first = 1 << (p[0] - 'a'), rest = 0;
            for (int i = 1; i < 7; i++) rest |= 1 << (p[i] - 'a');
            int cnt = 0;
            for (int sub = rest; ; sub = (sub - 1) & rest) {   // every subset of the other 6 letters
                auto it = freq.find(sub | first);               // the first letter is mandatory
                if (it != freq.end()) cnt += it->second;
                if (sub == 0) break;
            }
            ans.push_back(cnt);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<string>& words, vector<string>& puzzles) {
    vector<int> r;
    for (auto &p : puzzles) { int c = 0; for (auto &w : words) { bool ok = w.find(p[0]) != string::npos; for (char ch : w) if (p.find(ch) == string::npos) ok = false; c += ok; } r.push_back(c); }
    return r;
}
int main() {
    bool ok = true;
    { vector<string> w{"aaaa","asas","able","ability","actt","actor","access"}, p{"aboveyz","abrodyz","abslute","absoryz","actresz","gaswxyz"};
      ok &= Solution().findNumOfValidWords(w, p) == vector<int>({1,1,3,2,4,0}); }
    { vector<string> w{"apple","pleas","please"}, p{"aelwxyz","aelpxyz","aelpsxy","saelpxy","xaelpsy"};
      ok &= Solution().findNumOfValidWords(w, p) == vector<int>({0,1,3,2,0}); }
    if (!ok) { cout << "FAIL 1178 examples\n"; return 0; }
    mt19937 rng(107);
    for (int it = 0; it < 300; it++) {
        int nw = 1 + rng() % 20, np = 1 + rng() % 10; vector<string> w(nw), p(np);
        for (auto &s : w) { int len = 4 + rng() % 5; for (int i = 0; i < len; i++) s += char('a' + rng() % 10); }
        for (auto &s : p) { string al = "abcdefghijkl"; shuffle(al.begin(), al.end(), rng); s = al.substr(0, 7); }
        if (Solution().findNumOfValidWords(w, p) != brute(w, p)) { cout << "FAIL 1178 brute\n"; return 0; }
    }
    cout << "OK 1178\n";
}
