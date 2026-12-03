// LC 2947 Count Beautiful Substrings I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int beautifulSubstrings(string s, int k) {
        int n = s.size(), ans = 0;
        auto isVowel = [](char c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };
        // n <= 1000: fix the left end, extend the right end and keep running counts
        for (int i = 0; i < n; i++) {
            int v = 0, c = 0;
            for (int j = i; j < n; j++) {
                if (isVowel(s[j])) v++; else c++;
                if (v == c && (v * c) % k == 0) ans++;   // v*c <= 250000, no overflow
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s, int k) {   // recount every substring from scratch
    int n = s.size(), ans = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        int v = 0;
        for (int t = i; t <= j; t++) v += string("aeiou").find(s[t]) != string::npos;
        int c = (j - i + 1) - v;
        if (v == c && (v * c) % k == 0) ans++;
    }
    return ans;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int k, int want, const char* tag) {
        int r = Solution().beautifulSubstrings(s, k);
        if (r != want) { ok = false; cout << "FAIL 2947 " << tag << " " << s << " k=" << k << " got " << r << " want " << want << "\n"; }
    };
    chk("baeyh", 2, 2, "ex1");
    chk("abba", 1, 3, "ex2");
    chk("bcdf", 1, 0, "ex3");
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 20, k = 1 + rng() % 10;
        string s(n, 'a'); for (auto& c : s) c = "abeiz"[rng() % 5];
        chk(s, k, brute(s, k), "brute");
    }
    cout << (ok ? "OK 2947" : "FAIL 2947") << "\n";
}
