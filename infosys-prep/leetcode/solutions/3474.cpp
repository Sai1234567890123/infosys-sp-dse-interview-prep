// LC 3474 Lexicographically Smallest Generated String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string generateString(string str1, string str2) {
        int n = str1.size(), m = str2.size(), L = n + m - 1;
        string w(L, '?');
        vector<bool> fixedPos(L, false);
        // 1. 'T' windows force characters; any clash means no answer
        for (int i = 0; i < n; i++) if (str1[i] == 'T')
            for (int j = 0; j < m; j++) {
                if (w[i + j] != '?' && w[i + j] != str2[j]) return "";
                w[i + j] = str2[j];
                fixedPos[i + j] = true;
            }
        // 2. everything free becomes 'a' (smallest)
        for (auto& c : w) if (c == '?') c = 'a';
        // 3. each 'F' window that still equals str2 must be broken:
        //    turn its rightmost free char into 'b' (changing as late as possible keeps it smallest)
        for (int i = 0; i < n; i++) if (str1[i] == 'F') {
            if (w.compare(i, m, str2) != 0) continue;
            int p = -1;
            for (int j = i + m - 1; j >= i; j--) if (!fixedPos[j]) { p = j; break; }
            if (p == -1) return "";            // window fully forced to equal str2
            w[p] = 'b';
            fixedPos[p] = true;                // keep it; later windows must not undo it
        }
        return w;
    }
};
// ---- tests ----
string brute(string s1, string s2) {
    int n = s1.size(), m = s2.size(), L = n + m - 1;
    string w(L, 'a');
    // enumerate in lexicographic order over alphabet a..c
    while (true) {
        bool good = true;
        for (int i = 0; i < n && good; i++) good = ((w.compare(i, m, s2) == 0) == (s1[i] == 'T'));
        if (good) return w;
        int p = L - 1;
        while (p >= 0 && w[p] == 'c') w[p--] = 'a';
        if (p < 0) return "";
        w[p]++;
    }
}
int main() {
    bool ok = true;
    auto chk = [&](string a, string b, string e) { if (Solution().generateString(a, b) != e) ok = false, cout << "FAIL 3474 ex\n"; };
    chk("TFTF", "ab", "ababa"); chk("TFTF", "abc", ""); chk("F", "d", "a");
    mt19937 rng(13);
    for (int t = 0; t < 500; t++) {
        int n = rng()%5+1, m = rng()%3+1; string a, b;
        for (int i = 0; i < n; i++) a += "TFF"[rng()%3];
        for (int i = 0; i < m; i++) b += "ab"[rng()%2];   // answers then only need letters a..c
        if (Solution().generateString(a, b) != brute(a, b)) { ok = false; cout << "FAIL 3474 brute " << a << " " << b << "\n"; break; }
    }
    if (ok) cout << "OK 3474\n";
}
