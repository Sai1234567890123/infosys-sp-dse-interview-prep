// LC 2376 Count Special Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // ways to fill `slots` positions using distinct digits from `avail` unused ones: avail P slots
    int perm(int avail, int slots) {
        int r = 1;
        for (int i = 0; i < slots; i++) r *= avail - i;
        return r;
    }
public:
    int countSpecialNumbers(int n) {
        string s = to_string(n);
        int L = s.size(), res = 0;
        // 1) numbers with fewer digits: first digit 1..9, rest any distinct digits
        for (int len = 1; len < L; len++) res += 9 * perm(9, len - 1);
        // 2) numbers with L digits, compared with n from the left
        vector<bool> used(10, false);
        for (int i = 0; i < L; i++) {
            int d = s[i] - '0';
            for (int c = (i == 0 ? 1 : 0); c < d; c++)          // put a smaller digit here
                if (!used[c]) res += perm(10 - i - 1, L - i - 1); // remaining positions are free
            if (used[d]) return res;                              // n's prefix repeats: stop
            used[d] = true;
        }
        return res + 1;                                           // n itself is special
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.countSpecialNumbers(20) == 19;
    ok &= sol.countSpecialNumbers(5) == 5;
    ok &= sol.countSpecialNumbers(135) == 110;
    int cnt = 0;
    for (int n = 1; n <= 200000 && ok; n++) {
        string s = to_string(n); set<char> st(s.begin(), s.end()); if (st.size() == s.size()) cnt++;
        if (n % 7 == 0 || n < 2000) if (sol.countSpecialNumbers(n) != cnt) ok = false;
    }
    puts(ok ? "OK 2376" : "FAIL 2376");
}
