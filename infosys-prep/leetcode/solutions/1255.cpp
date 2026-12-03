// LC 1255 Maximum Score Words Formed by Letters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScoreWords(vector<string>& words, vector<char>& letters, vector<int>& score) {
        vector<int> have(26, 0);
        for (char c : letters) have[c - 'a']++;
        int best = 0;
        // backtracking: for each word decide take / skip (2^14 subsets at most)
        function<void(int, int)> go = [&](int i, int cur) {
            if (i == (int)words.size()) { best = max(best, cur); return; }
            go(i + 1, cur);                                   // skip word i
            bool fits = true; int gain = 0;
            for (char c : words[i]) { if (--have[c - 'a'] < 0) fits = false; gain += score[c - 'a']; }
            if (fits) go(i + 1, cur + gain);                  // take word i if the letters suffice
            for (char c : words[i]) have[c - 'a']++;          // undo
        };
        go(0, 0);
        return best;
    }
};
// ---- tests ----
int brute(vector<string>& w, vector<char>& letters, vector<int>& score) { // plain bitmask enumeration
    int n = w.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> cnt(26, 0); int s = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) for (char c : w[i]) { cnt[c - 'a']++; s += score[c - 'a']; }
        for (char c : letters) cnt[c - 'a']--;
        if (*max_element(cnt.begin(), cnt.end()) <= 0) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    {
        vector<string> w = {"dog","cat","dad","good"}; vector<char> l = {'a','a','c','d','d','d','g','o','o'};
        vector<int> sc = {1,0,9,5,0,0,3,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0};
        if (Solution().maxScoreWords(w, l, sc) != 23) { ok = false; cout << "FAIL 1255 ex1\n"; }
    }
    {
        vector<string> w = {"xxxz","ax","bx","cx"}; vector<char> l = {'z','a','b','c','x','x','x'};
        vector<int> sc = {4,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,10};
        if (Solution().maxScoreWords(w, l, sc) != 27) { ok = false; cout << "FAIL 1255 ex2\n"; }
    }
    {
        vector<string> w = {"leetcode"}; vector<char> l = {'l','e','t','c','o','d'};
        vector<int> sc = {0,0,1,1,1,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0,0,0,0,0,0};
        if (Solution().maxScoreWords(w, l, sc) != 0) { ok = false; cout << "FAIL 1255 ex3\n"; }
    }
    mt19937 rng(12);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<string> w(n); for (auto& s : w) { int L = rng() % 4 + 1; s = ""; for (int j = 0; j < L; j++) s += 'a' + rng() % 5; }
        int L = rng() % 15 + 1; vector<char> l(L); for (auto& c : l) c = 'a' + rng() % 5;
        vector<int> sc(26); for (auto& x : sc) x = rng() % 11;
        if (Solution().maxScoreWords(w, l, sc) != brute(w, l, sc)) { ok = false; cout << "FAIL 1255 brute\n"; }
    }
    if (ok) cout << "OK 1255\n";
}
