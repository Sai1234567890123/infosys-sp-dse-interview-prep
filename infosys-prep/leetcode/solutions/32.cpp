// LC 32 Longest Valid Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> st;
        st.push(-1);                       // index just before the current valid run
        int best = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') st.push(i);
            else {
                st.pop();                  // match with the last '(' (or drop the base)
                if (st.empty()) st.push(i); // unmatched ')': it becomes the new base
                else best = max(best, i - st.top()); // valid run from st.top()+1 to i
            }
        }
        return best;
    }
};
// ---- tests ----
bool valid(const string& t) { int b = 0; for (char c : t) { b += c == '(' ? 1 : -1; if (b < 0) return false; } return b == 0; }
int brute(const string& s) { int best = 0, n = s.size(); for (int i = 0; i < n; i++) for (int j = i; j < n; j++) if (valid(s.substr(i, j - i + 1))) best = max(best, j - i + 1); return best; }
int main() {
    bool ok = true;
    vector<string> in = {"(()", ")()())", ""}; vector<int> out = {2,4,0};
    for (int i = 0; i < 3; i++) if (Solution().longestValidParentheses(in[i]) != out[i]) { ok = false; cout << "FAIL 32 ex" << i + 1 << "\n"; }
    mt19937 rng(9);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 13; string s; for (int i = 0; i < n; i++) s += rng() % 2 ? '(' : ')';
        if (Solution().longestValidParentheses(s) != brute(s)) { ok = false; cout << "FAIL 32 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 32\n";
}
