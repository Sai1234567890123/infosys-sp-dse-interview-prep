// LC 20 Valid Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        for (char c : s) {
            if (c == '(' || c == '[' || c == '{') { st.push(c); continue; }
            if (st.empty()) return false;                         // closer with nothing open
            char o = st.top(); st.pop();
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{'))
                return false;                                     // must close the most recent opener
        }
        return st.empty();                                        // nothing left unclosed
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<string> in = {"()","()[]{}","(]","([])","([)]"}; vector<bool> out = {true,true,false,true,false};
    for (int i = 0; i < 5; i++) if (Solution().isValid(in[i]) != out[i]) { ok = false; cout << "FAIL 20 ex" << i + 1 << "\n"; }
    if (ok) cout << "OK 20\n";
}
