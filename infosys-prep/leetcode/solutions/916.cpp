// LC 916 Word Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> wordSubsets(vector<string>& words1, vector<string>& words2) {
        int need[26] = {};                     // max count of each letter required by any b
        for (auto& b : words2) {
            int c[26] = {};
            for (char ch : b) c[ch - 'a']++;
            for (int i = 0; i < 26; i++) need[i] = max(need[i], c[i]);
        }
        vector<string> res;
        for (auto& a : words1) {
            int c[26] = {};
            for (char ch : a) c[ch - 'a']++;
            bool ok = true;
            for (int i = 0; i < 26 && ok; i++) if (c[i] < need[i]) ok = false;
            if (ok) res.push_back(a);          // a covers the merged requirement -> covers every b
        }
        return res;
    }
};
// ---- tests ----
vector<string> brute(vector<string>& w1, vector<string>& w2) {
    vector<string> res;
    for (auto& a : w1) {
        bool all = true;
        for (auto& b : w2) for (char ch = 'a'; ch <= 'z'; ch++)
            if (count(b.begin(), b.end(), ch) > count(a.begin(), a.end(), ch)) all = false;
        if (all) res.push_back(a);
    }
    return res;
}
vector<string> srt(vector<string> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<string> a{"amazon","apple","facebook","google","leetcode"}, b{"e","o"};
      ok &= srt(Solution().wordSubsets(a, b)) == srt({"facebook","google","leetcode"}); }
    { vector<string> a{"amazon","apple","facebook","google","leetcode"}, b{"lc","eo"};
      ok &= srt(Solution().wordSubsets(a, b)) == srt({"leetcode"}); }
    { vector<string> a{"acaac","cccbb","aacbb","caacc","bcbbb"}, b{"c","cc","b"};
      ok &= srt(Solution().wordSubsets(a, b)) == srt({"cccbb"}); }
    mt19937 rng(79);
    auto rs = [&](int mx) { string s(1 + rng() % mx, 'a'); for (auto& c : s) c = 'a' + rng() % 3; return s; };
    for (int it = 0; it < 400 && ok; it++) {
        set<string> u; int n1 = 1 + rng() % 6, n2 = 1 + rng() % 3;
        while ((int)u.size() < n1) u.insert(rs(6));
        vector<string> a(u.begin(), u.end()), b; for (int i = 0; i < n2; i++) b.push_back(rs(3));
        if (srt(Solution().wordSubsets(a, b)) != srt(brute(a, b))) { ok = false; cout << "FAIL 916 case\n"; }
    }
    cout << (ok ? "OK 916" : "FAIL 916") << "\n";
}
