// LC 1839 Longest Substring Of All Vowels in Order
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestBeautifulSubstring(string word) {
        int n = word.size(), best = 0;
        int start = 0, kinds = 1;                     // current sorted run starts at 'start', has 'kinds' distinct vowels
        for (int i = 1; i < n; i++) {
            if (word[i] < word[i - 1]) {              // order broken: a new run starts here
                start = i; kinds = 1;
            } else if (word[i] > word[i - 1]) {
                kinds++;                              // moved to the next vowel (5 kinds forces a..u)
            }
            if (kinds == 5) best = max(best, i - start + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& w) {
    int n = w.size(), best = 0;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            string t = w.substr(i, j - i + 1);
            if (!is_sorted(t.begin(), t.end())) continue;
            set<char> st(t.begin(), t.end());
            if (st.size() == 5) best = max(best, j - i + 1);
        }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) {
        int got = Solution().longestBeautifulSubstring(s);
        if (got != exp) { ok = false; cout << "FAIL 1839 " << s << " got " << got << " exp " << exp << "\n"; }
    };
    chk("aeiaaioaaaaeiiiiouuuooaauuaeiu", 13); chk("aeeeiiiioooauuuaeiou", 5); chk("a", 0);
    mt19937 rng(23);
    const string V = "aeiou";
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 20; string s;
        int cur = 0;
        for (int i = 0; i < n; i++) { if (rng() % 3 == 0) cur = rng() % 5; else if (rng() % 2) cur = min(4, cur + 1); s += V[cur]; }
        chk(s, brute(s));
    }
    cout << (ok ? "OK 1839" : "FAIL 1839") << "\n";
}
