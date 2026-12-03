// LC 2416 Sum of Prefix Scores of Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> sumPrefixScores(vector<string>& words) {
        vector<array<int, 26>> child(1);   // trie; child[v][c] = next node or 0
        vector<int> cnt(1, 0);             // cnt[v] = number of words passing through node v
        child[0].fill(0);
        for (auto& w : words) {
            int v = 0;
            for (char ch : w) {
                int c = ch - 'a';
                if (!child[v][c]) {
                    child[v][c] = child.size();
                    child.emplace_back(); child.back().fill(0);
                    cnt.push_back(0);
                }
                v = child[v][c];
                cnt[v]++;                  // this prefix is shared by one more word
            }
        }
        vector<int> ans;
        for (auto& w : words) {
            int v = 0, sum = 0;
            for (char ch : w) { v = child[v][ch - 'a']; sum += cnt[v]; }   // add score of each prefix
            ans.push_back(sum);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<string>& w) {
    vector<int> r;
    for (auto& a : w) {
        int s = 0;
        for (size_t L = 1; L <= a.size(); L++) for (auto& b : w) if (b.compare(0, L, a, 0, L) == 0 && b.size() >= L) s++;
        r.push_back(s);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<string> w{"abc","ab","bc","b"}; ok &= Solution().sumPrefixScores(w) == vector<int>{5,4,3,2}; }
    { vector<string> w{"abcd"}; ok &= Solution().sumPrefixScores(w) == vector<int>{4}; }
    mt19937 rng(107);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<string> w(n);
        for (auto& s : w) { s.assign(1 + rng() % 5, 'a'); for (auto& c : s) c = 'a' + rng() % 2; }
        if (Solution().sumPrefixScores(w) != brute(w)) { ok = false; cout << "FAIL 2416 case\n"; }
    }
    { vector<string> w(1000, string(1000, 'z')); auto r = Solution().sumPrefixScores(w); ok &= r[0] == 1000000; }   // max size
    cout << (ok ? "OK 2416" : "FAIL 2416") << "\n";
}
