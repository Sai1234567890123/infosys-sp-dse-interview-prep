// LC 224 Basic Calculator
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int calculate(string s) {
        long long result = 0;            // value of the current bracket level so far
        int sign = 1;                    // sign in front of the next number or bracket
        stack<pair<long long, int>> st;  // saved (result, sign) of outer levels
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (isdigit(c)) {
                long long num = 0;
                while (i < s.size() && isdigit(s[i])) num = num * 10 + (s[i++] - '0');
                i--;
                result += sign * num;
            } else if (c == '+') sign = 1;
            else if (c == '-') sign = -1;           // also handles unary minus
            else if (c == '(') {                    // start a fresh level, remember the outer one
                st.push({result, sign});
                result = 0; sign = 1;
            } else if (c == ')') {                  // close: outer + sign * inner
                auto [outer, sg] = st.top(); st.pop();
                result = outer + sg * result;
            }
        }
        return (int)result;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().calculate("1 + 1") == 2;
    ok &= Solution().calculate(" 2-1 + 2 ") == 3;
    ok &= Solution().calculate("(1+(4+5+2)-3)+(6+8)") == 23;
    ok &= Solution().calculate("-(2 + 3)") == -5;
    ok &= Solution().calculate("1-(     -2)") == 3;
    ok &= Solution().calculate("- (3 + (4 + 5))") == -12;
    cout << (ok ? "OK 224" : "FAIL 224") << "\n";
}
