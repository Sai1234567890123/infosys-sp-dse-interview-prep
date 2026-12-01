// LC 22 Generate Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
    void go(int open, int close, int n, string& cur, vector<string>& out) {
        if ((int)cur.size() == 2 * n) { out.push_back(cur); return; }
        if (open < n) { cur.push_back('('); go(open + 1, close, n, cur, out); cur.pop_back(); }      // can still open
        if (close < open) { cur.push_back(')'); go(open, close + 1, n, cur, out); cur.pop_back(); }  // close only a matched one
    }
public:
    vector<string> generateParenthesis(int n) {
        vector<string> out; string cur;
        go(0, 0, n, cur, out);
        return out;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    auto r = sol.generateParenthesis(3); sort(r.begin(), r.end());
    vector<string> e = {"((()))","(()())","(())()","()(())","()()()"}; sort(e.begin(), e.end());
    ok &= r == e;
    ok &= sol.generateParenthesis(1) == vector<string>({"()"});
    long long cat[9] = {1,1,2,5,14,42,132,429,1430};
    for (int n = 1; n <= 8; n++) ok &= (long long)sol.generateParenthesis(n).size() == cat[n];
    puts(ok ? "OK 22" : "FAIL 22");
}
