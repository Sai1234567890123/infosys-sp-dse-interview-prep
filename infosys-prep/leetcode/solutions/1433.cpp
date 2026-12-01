// LC 1433 Check If a String Can Break Another String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkIfCanBreak(string s1, string s2) {
        sort(s1.begin(), s1.end());
        sort(s2.begin(), s2.end());
        // the best chance for x to break y is to match both in sorted order
        bool b12 = true, b21 = true;
        for (int i = 0; i < (int)s1.size(); i++) {
            if (s1[i] < s2[i]) b12 = false;          // s1 can no longer break s2
            if (s2[i] < s1[i]) b21 = false;          // s2 can no longer break s1
        }
        return b12 || b21;
    }
};
// ---- tests ----
bool brute(string a, string b) {
    sort(a.begin(), a.end());
    do {   // fix b's order, try every order of a
        bool x = true, y = true;
        for (size_t i = 0; i < a.size(); i++) { if (a[i] < b[i]) x = false; if (b[i] < a[i]) y = false; }
        if (x || y) return true;
    } while (next_permutation(a.begin(), a.end()));
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().checkIfCanBreak("abc", "xya") == true;
    ok &= Solution().checkIfCanBreak("abe", "acd") == false;
    ok &= Solution().checkIfCanBreak("leetcodee", "interview") == true;
    mt19937 rng(127);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; string a, b; for (int i = 0; i < n; i++) { a += char('a' + rng() % 5); b += char('a' + rng() % 5); }
        if (Solution().checkIfCanBreak(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 1433" : "FAIL 1433") << "\n";
}
