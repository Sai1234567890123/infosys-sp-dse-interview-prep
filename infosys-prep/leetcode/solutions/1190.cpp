// LC 1190 Reverse Substrings Between Each Pair of Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string reverseParentheses(string s) {
        int n = s.size();
        vector<int> pair(n, -1);                     // pair[i] = index of the matching bracket
        stack<int> st;
        for (int i = 0; i < n; i++) {
            if (s[i] == '(') st.push(i);
            else if (s[i] == ')') { int j = st.top(); st.pop(); pair[i] = j; pair[j] = i; }
        }
        string res;
        // walk the string; on a bracket, jump to its partner and turn around
        for (int i = 0, dir = 1; i < n; i += dir) {
            if (s[i] == '(' || s[i] == ')') { i = pair[i]; dir = -dir; }
            else res += s[i];
        }
        return res;
    }
};
// ---- tests ----
string brute(const string& s) {                     // stack of partial strings, reverse on ')'
    vector<string> st{""};
    for (char c : s) {
        if (c == '(') st.push_back("");
        else if (c == ')') { string t = st.back(); st.pop_back(); reverse(t.begin(), t.end()); st.back() += t; }
        else st.back() += c;
    }
    return st[0];
}
int main() {
    bool ok = true;
    ok &= Solution().reverseParentheses("(abcd)") == "dcba";
    ok &= Solution().reverseParentheses("(u(love)i)") == "iloveu";
    ok &= Solution().reverseParentheses("(ed(et(oc))el)") == "leetcode";
    if (!ok) { cout << "FAIL 1190 examples\n"; return 0; }
    mt19937 rng(107);
    for (int it = 0; it < 500; it++) {
        string s; int open = 0, L = 1 + rng() % 20;
        for (int i = 0; i < L; i++) {
            int r = rng() % 4;
            if (r == 0) { s += '('; open++; } else if (r == 1 && open) { s += ')'; open--; } else s += char('a' + rng() % 5);
        }
        while (open--) s += ')';
        if (Solution().reverseParentheses(s) != brute(s)) { cout << "FAIL 1190 brute\n"; return 0; }
    }
    cout << "OK 1190\n";
}
