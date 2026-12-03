// LC 394 Decode String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string decodeString(string s) {
        vector<pair<string,int>> st;          // saved (string before '[', repeat count)
        string cur; int num = 0;
        for (char c : s) {
            if (isdigit(c)) num = num * 10 + (c - '0');          // counts can have several digits
            else if (c == '[') { st.push_back({cur, num}); cur = ""; num = 0; }
            else if (c == ']') {
                auto [prev, k] = st.back(); st.pop_back();
                string rep; for (int i = 0; i < k; i++) rep += cur;  // repeat the inner block
                cur = prev + rep;
            }
            else cur += c;
        }
        return cur;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().decodeString("3[a]2[bc]") == "aaabcbc";
    ok &= Solution().decodeString("3[a2[c]]") == "accaccacc";
    ok &= Solution().decodeString("2[abc]3[cd]ef") == "abcabccdcdcdef";
    ok &= Solution().decodeString("10[a]") == string(10, 'a');
    cout << (ok ? "OK 394" : "FAIL 394") << "\n";
}
