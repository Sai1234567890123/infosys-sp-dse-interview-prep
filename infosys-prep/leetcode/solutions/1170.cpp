// LC 1170 Compare Strings by Frequency of the Smallest Character
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> numSmallerByFrequency(vector<string>& queries, vector<string>& words) {
        vector<int> fw;
        for (auto& w : words) fw.push_back(f(w));
        sort(fw.begin(), fw.end());
        vector<int> ans;
        for (auto& q : queries) {
            int fq = f(q);
            // words with f(W) > fq are everything after upper_bound
            ans.push_back(fw.end() - upper_bound(fw.begin(), fw.end(), fq));
        }
        return ans;
    }
private:
    int f(const string& s) {   // count of the smallest character
        char mn = *min_element(s.begin(), s.end());
        return count(s.begin(), s.end(), mn);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<string> q, vector<string> w, vector<int> exp) { if (Solution().numSmallerByFrequency(q, w) != exp) { ok = false; puts("FAIL 1170"); } };
    chk({"cbd"}, {"zaaaz"}, {1});
    chk({"bbb","cc"}, {"a","aa","aaa","aaaa"}, {1,2});
    mt19937 rng(1);
    auto rs = [&]() { string s; int L = rng() % 6 + 1; for (int i = 0; i < L; i++) s += char('a' + rng() % 3); return s; };
    auto fb = [](string s) { char m = 'z'; for (char c : s) m = min(m, c); int k = 0; for (char c : s) k += c == m; return k; };
    for (int t = 0; t < 300; t++) {
        vector<string> q(rng() % 5 + 1), w(rng() % 6 + 1); for (auto& x : q) x = rs(); for (auto& x : w) x = rs();
        vector<int> exp; for (auto& x : q) { int c = 0; for (auto& y : w) c += fb(x) < fb(y); exp.push_back(c); }
        chk(q, w, exp);
    }
    if (ok) puts("OK 1170");
}
