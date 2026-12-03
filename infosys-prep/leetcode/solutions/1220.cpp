// LC 1220 Count Vowels Permutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countVowelPermutation(int n) {
        const long long MOD = 1e9 + 7;
        // count of strings of current length ending in a, e, i, o, u
        long long a = 1, e = 1, i = 1, o = 1, u = 1;
        for (int len = 2; len <= n; len++) {
            // rules: a->e, e->a/i, i->a/e/o/u, o->i/u, u->a ; so look at what may come BEFORE each
            long long na = (e + i + u) % MOD;   // e, i, u can be followed by a
            long long ne = (a + i) % MOD;       // a, i can be followed by e
            long long ni = (e + o) % MOD;       // e, o can be followed by i
            long long no = i;                   // only i can be followed by o
            long long nu = (i + o) % MOD;       // i, o can be followed by u
            a = na; e = ne; i = ni; o = no; u = nu;
        }
        return (a + e + i + o + u) % MOD;
    }
};
// ---- tests ----
int brute(int n) {
    map<char, string> nx{{'a',"e"},{'e',"ai"},{'i',"aeou"},{'o',"iu"},{'u',"a"}};
    function<int(char,int)> go = [&](char c, int left) { if (left == 0) return 1; int r = 0; for (char d : nx[c]) r += go(d, left - 1); return r; };
    int r = 0; for (char c : string("aeiou")) r += go(c, n - 1); return r;
}
int main() {
    bool ok = true;
    ok &= Solution().countVowelPermutation(1) == 5;
    ok &= Solution().countVowelPermutation(2) == 10;
    ok &= Solution().countVowelPermutation(5) == 68;
    for (int n = 1; n <= 12 && ok; n++) if (Solution().countVowelPermutation(n) != brute(n)) ok = false;
    cout << (ok ? "OK 1220" : "FAIL 1220") << "\n";
}
