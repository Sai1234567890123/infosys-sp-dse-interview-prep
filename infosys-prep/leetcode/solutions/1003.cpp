// LC 1003 Check If Word Is Valid After Substitutions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isValid(string s) {
        string st;                       // string used as a stack
        for (char c : s) {
            st.push_back(c);
            int n = st.size();
            // the most recently completed "abc" can always be removed first
            if (n >= 3 && st[n - 3] == 'a' && st[n - 2] == 'b' && st[n - 1] == 'c') st.resize(n - 3);
        }
        return st.empty();
    }
};
// ---- tests ----
bool brute(string s) {   // delete "abc" anywhere until stuck
    size_t p;
    while ((p = s.find("abc")) != string::npos) s.erase(p, 3);
    return s.empty();
}
int main() {
    bool ok = true;
    ok &= Solution().isValid("aabcbc") == true;
    ok &= Solution().isValid("abcabcababcc") == true;
    ok &= Solution().isValid("abccba") == false;
    if (!ok) { cout << "FAIL 1003 examples\n"; return 0; }
    mt19937 rng(47);
    for (int it = 0; it < 600; it++) {
        string s;
        if (it % 2) { int ops = 1 + rng() % 5; for (int i = 0; i < ops; i++) s.insert(rng() % (s.size() + 1), "abc"); }
        if (it % 3 == 0 || s.empty()) { int n = 1 + rng() % 9; for (int i = 0; i < n; i++) s += "abc"[rng() % 3]; }
        if (Solution().isValid(s) != brute(s)) { cout << "FAIL 1003 brute\n"; return 0; }
    }
    cout << "OK 1003\n";
}
