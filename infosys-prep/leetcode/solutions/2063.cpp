// LC 2063 Vowels of All Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countVowels(string word) {
        long long n = word.size(), ans = 0;
        for (long long i = 0; i < n; i++)
            if (string("aeiou").find(word[i]) != string::npos)
                ans += (i + 1) * (n - i);   // substrings containing index i: (i+1) starts x (n-i) ends
        return ans;
    }
};
// ---- tests ----
long long brute(string w) {
    long long t = 0; int n = w.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) for (int k = i; k <= j; k++) t += string("aeiou").find(w[k]) != string::npos;
    return t;
}
int main() {
    bool ok = true;
    auto chk = [&](string w, long long e) { if (Solution().countVowels(w) != e) ok = false, cout << "FAIL 2063 ex\n"; };
    chk("aba", 6); chk("abc", 3); chk("ltcd", 0);
    mt19937 rng(5);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 12 + 1; string w; for (int i = 0; i < n; i++) w += "abeixo"[rng() % 6];
        if (Solution().countVowels(w) != brute(w)) { ok = false; cout << "FAIL 2063 brute\n"; break; }
    }
    if (ok) cout << "OK 2063\n";
}
