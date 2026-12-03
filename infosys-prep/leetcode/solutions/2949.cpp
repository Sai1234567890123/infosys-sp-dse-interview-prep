// LC 2949 Count Beautiful Substrings II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long beautifulSubstrings(string s, int k) {
        // Beautiful: vowels == consonants = v and v*v % k == 0.
        // v*v % k == 0  <=>  v is a multiple of d, the smallest d with d*d % k == 0,
        // so the substring length 2v must be a multiple of 2d.
        int d = 1;
        while (d * d % k != 0) d++;
        int period = 2 * d;
        // prefix balance = vowels - consonants; a substring (i, j] has v == c iff balance equal,
        // and its length j - i is a multiple of period iff i % period == j % period
        auto isVowel = [](char c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };
        map<pair<int,int>, long long> cnt;      // (index mod period, balance) -> count
        int bal = 0; long long ans = 0;
        cnt[{0, 0}] = 1;                        // empty prefix at index 0
        for (int j = 1; j <= (int)s.size(); j++) {
            bal += isVowel(s[j - 1]) ? 1 : -1;
            ans += cnt[{j % period, bal}]++;     // pair with every earlier matching prefix
        }
        return ans;
    }
};
// ---- tests ----
long long brute(string s, int k) {
    long long c = 0; string V = "aeiou";
    for (size_t i = 0; i < s.size(); i++) { long long v = 0, w = 0; for (size_t j = i; j < s.size(); j++) { if (V.find(s[j]) != string::npos) v++; else w++; if (v == w && v * w % k == 0) c++; } }
    return c;
}
int main() {
    bool ok = true;
    if (Solution().beautifulSubstrings("baeyh", 2) != 2) { ok = false; cout << "FAIL 2949 ex1\n"; }
    if (Solution().beautifulSubstrings("abba", 1) != 3) { ok = false; cout << "FAIL 2949 ex2\n"; }
    if (Solution().beautifulSubstrings("bcdf", 1) != 0) { ok = false; cout << "FAIL 2949 ex3\n"; }
    mt19937 rng(23);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 30 + 1; string s; for (int i = 0; i < n; i++) s += "abeci"[rng() % 5]; int k = rng() % 40 + 1;
        if (Solution().beautifulSubstrings(s, k) != brute(s, k)) { ok = false; cout << "FAIL 2949 brute\n"; }
    }
    if (ok) cout << "OK 2949\n";
}
