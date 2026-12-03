// LC 3305 Count of Substrings Containing Every Vowel and K Consonants I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countOfSubstrings(string word, int k) {
        auto vowelId = [](char c) {
            const string v = "aeiou";
            size_t p = v.find(c);
            return p == string::npos ? -1 : (int)p;
        };
        int n = word.size(), res = 0;
        for (int i = 0; i < n; i++) {                 // fix the start, extend the end
            int mask = 0, cons = 0;
            for (int j = i; j < n; j++) {
                int id = vowelId(word[j]);
                if (id >= 0) mask |= 1 << id; else cons++;
                if (cons > k) break;                  // consonants only grow: stop early
                if (mask == 31 && cons == k) res++;
            }
        }
        return res;
    }
};
// ---- tests ----
int brute(const string& w, int k) {
    int n = w.size(), r = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        set<char> v; int c = 0;
        for (int t = i; t <= j; t++) { if (string("aeiou").find(w[t]) != string::npos) v.insert(w[t]); else c++; }
        r += (v.size() == 5 && c == k);
    }
    return r;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.countOfSubstrings("aeioqq", 1) == 0;
    ok &= sol.countOfSubstrings("aeiou", 0) == 1;
    ok &= sol.countOfSubstrings("ieaouqqieaouqq", 1) == 3;
    mt19937 rng(29);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 15 + 5; string s(n, 'a'); const string al = "aeioubc";
        for (char& c : s) c = al[rng() % al.size()];
        int k = rng() % (n - 4);
        if (sol.countOfSubstrings(s, k) != brute(s, k)) ok = false;
    }
    puts(ok ? "OK 3305" : "FAIL 3305");
}
