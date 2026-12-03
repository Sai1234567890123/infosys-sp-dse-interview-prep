// LC 2135 Count Words Obtained After Adding a Letter
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int wordCount(vector<string>& startWords, vector<string>& targetWords) {
        // letters are distinct and order can be rearranged, so a word is just a 26-bit set
        auto mask = [](const string& w) { int m = 0; for (char c : w) m |= 1 << (c - 'a'); return m; };
        unordered_set<int> starts;
        for (auto& w : startWords) starts.insert(mask(w));
        int cnt = 0;
        for (auto& w : targetWords) {
            int m = mask(w);
            for (char c : w)                              // undo the appended letter, one choice at a time
                if (starts.count(m ^ (1 << (c - 'a')))) { cnt++; break; }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(const vector<string>& S, const vector<string>& T) {
    int c = 0;
    for (auto& t : T) {
        bool f = false;
        for (auto& s : S) {
            if (s.size() + 1 != t.size()) continue;
            bool all = true; for (char ch : s) if (t.find(ch) == string::npos) all = false;
            if (all) f = true;
        }
        c += f;
    }
    return c;
}
string rndWord(mt19937& rng) {
    string a = "abcdef"; shuffle(a.begin(), a.end(), rng); return a.substr(0, 1 + rng() % 5);
}
int main() {
    bool ok = true;
    { vector<string> s{"ant","act","tack"}, t{"tack","act","acti"}; ok &= Solution().wordCount(s, t) == 2; }
    { vector<string> s{"ab","a"}, t{"abc","abcd"}; ok &= Solution().wordCount(s, t) == 1; }
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        vector<string> s(1 + rng() % 6), t(1 + rng() % 6);
        for (auto& w : s) w = rndWord(rng);
        for (auto& w : t) w = rndWord(rng);
        if (Solution().wordCount(s, t) != brute(s, t)) ok = false;
    }
    cout << (ok ? "OK 2135" : "FAIL 2135") << "\n";
}
