// LC 2575 Find the Divisibility Array of a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> divisibilityArray(string word, int m) {
        vector<int> div;
        long long r = 0;                              // value of the current prefix mod m
        for (char c : word) {
            r = (r * 10 + (c - '0')) % m;             // r < 1e9, so r*10+9 fits in long long
            div.push_back(r == 0 ? 1 : 0);
        }
        return div;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string w, int m, vector<int> exp) {
        if (Solution().divisibilityArray(w, m) != exp) { ok = false; cout << "FAIL 2575 " << w << "\n"; }
    };
    chk("998244353", 3, {1,1,0,0,0,1,1,0,0});
    chk("1010", 10, {0,1,0,1});
    mt19937 rng(109);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 18; string w; for (int i = 0; i < n; i++) w += char('0' + rng() % 10);
        int m = (it % 2) ? 1 + rng() % 20 : 1 + rng() % 1000000000;
        vector<int> exp;
        for (int i = 1; i <= n; i++) exp.push_back(stoull(w.substr(0, i)) % m == 0);   // exact prefix value
        chk(w, m, exp);
    }
    cout << (ok ? "OK 2575" : "FAIL 2575") << "\n";
}
