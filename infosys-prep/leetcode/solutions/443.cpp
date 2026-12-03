// LC 443 String Compression
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int compress(vector<char>& chars) {
        int n = chars.size(), w = 0;            // w = write index (never passes the read index)
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && chars[j] == chars[i]) j++;   // group is chars[i..j-1]
            chars[w++] = chars[i];
            int len = j - i;
            if (len > 1) {
                int start = w;
                for (; len > 0; len /= 10) chars[w++] = char('0' + len % 10);  // digits, reversed
                reverse(chars.begin() + start, chars.begin() + w);
            }
            i = j;
        }
        return w;
    }
};
// ---- tests ----
string brute(const vector<char>& c) {
    string s;
    for (size_t i = 0; i < c.size(); ) {
        size_t j = i; while (j < c.size() && c[j] == c[i]) j++;
        s += c[i]; if (j - i > 1) s += to_string(j - i);
        i = j;
    }
    return s;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<char> c, string exp) {
        vector<char> a = c;
        int got = Solution().compress(a);
        if (got != (int)exp.size() || string(a.begin(), a.begin() + got) != exp) {
            ok = false; cout << "FAIL 443 got len " << got << " exp " << exp << "\n";
        }
    };
    chk({'a','a','b','b','c','c','c'}, "a2b2c3");
    chk({'a'}, "a");
    chk({'a','b','b','b','b','b','b','b','b','b','b','b','b'}, "ab12");
    mt19937 rng(19);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 150; vector<char> c;
        while ((int)c.size() < n) { char ch = "ab1#"[rng() % 4]; int run = 1 + rng() % 25; for (int k = 0; k < run; k++) c.push_back(ch); }
        chk(c, brute(c));
    }
    cout << (ok ? "OK 443" : "FAIL 443") << "\n";
}
