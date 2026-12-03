// LC 3306 Count of Substrings Containing Every Vowel and K Consonants II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static int vid(char c) {
        switch (c) { case 'a': return 0; case 'e': return 1; case 'i': return 2; case 'o': return 3; case 'u': return 4; }
        return -1;
    }
    // substrings with every vowel and AT LEAST c consonants
    long long atLeast(const string& w, int c) {
        int cnt[5] = {0}, kinds = 0, cons = 0, l = 0;
        long long res = 0;
        for (int r = 0; r < (int)w.size(); r++) {
            int v = vid(w[r]);
            if (v < 0) cons++;
            else if (cnt[v]++ == 0) kinds++;
            // move l right while [l, r] is still valid; then every start < l is valid for this r
            while (kinds == 5 && cons >= c) {
                int u = vid(w[l]);
                if (u < 0) cons--;
                else if (--cnt[u] == 0) kinds--;
                l++;
            }
            res += l;
        }
        return res;
    }
public:
    long long countOfSubstrings(string word, int k) {
        return atLeast(word, k) - atLeast(word, k + 1);   // exactly k = (>= k) - (>= k+1)
    }
};
// ---- tests ----
long long brute(const string& w, int k) {
    long long c = 0; int n = w.size();
    for (int i = 0; i < n; i++) {
        set<char> v; int cons = 0;
        for (int j = i; j < n; j++) {
            if (string("aeiou").find(w[j]) != string::npos) v.insert(w[j]); else cons++;
            if (v.size() == 5 && cons == k) c++;
        }
    }
    return c;
}
int main() {
    bool ok = true;
    vector<tuple<string, int, long long>> tests = {{"aeioqq", 1, 0}, {"aeiou", 0, 1}, {"ieaouqqieaouqq", 1, 3}};
    for (auto& [w, k, exp] : tests) {
        long long got = Solution().countOfSubstrings(w, k);
        if (got != exp) { ok = false; cout << "FAIL 3306 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3306);
    string alpha = "aeiouxy";
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 5; string w(n, 'a'); for (auto& ch : w) ch = alpha[rng() % alpha.size()];
        int k = rng() % (n - 4);
        long long g = Solution().countOfSubstrings(w, k), b = brute(w, k);
        if (g != b) { ok = false; cout << "FAIL 3306 random " << w << " k=" << k << " got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3306\n";
}
