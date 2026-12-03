// LC 1006 Clumsy Factorial
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int clumsy(int n) {
        // stack of terms that will be added at the end; * and / act on the top term
        vector<long long> st = {n};
        int op = 0;                                   // 0:*, 1:/, 2:+, 3:-
        for (int x = n - 1; x >= 1; x--, op = (op + 1) % 4) {
            if (op == 0) st.back() *= x;
            else if (op == 1) st.back() /= x;         // all values positive, so / is floor
            else if (op == 2) st.push_back(x);
            else st.push_back(-x);
        }
        long long s = 0;
        for (long long v : st) s += v;
        return (int)s;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.clumsy(4) == 7;
    ok &= sol.clumsy(10) == 12;
    ok &= sol.clumsy(1) == 1;
    ok &= sol.clumsy(2) == 2;
    ok &= sol.clumsy(3) == 6;
    ok &= sol.clumsy(5) == 7;    // 5*4/3 + 2 - 1 = 6 + 1 = 7
    puts(ok ? "OK 1006" : "FAIL 1006");
}
