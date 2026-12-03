// LC 591 Tag Validator
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isValid(string code) {
        vector<string> st;                         // stack of open tag names
        int n = code.size(), i = 0;
        while (i < n) {
            if (i > 0 && st.empty()) return false; // something outside the single root tag
            if (code.compare(i, 9, "<![CDATA[") == 0) {
                if (st.empty()) return false;      // cdata must be inside a tag
                size_t j = code.find("]]>", i + 9);
                if (j == string::npos) return false;
                i = j + 3;                         // skip cdata content as plain text
            } else if (code.compare(i, 2, "</") == 0) {
                size_t j = code.find('>', i + 2);
                if (j == string::npos) return false;
                string name = code.substr(i + 2, j - i - 2);
                if (st.empty() || st.back() != name) return false;  // must close the latest open tag
                st.pop_back();
                i = j + 1;
            } else if (code[i] == '<') {
                size_t j = code.find('>', i + 1);
                if (j == string::npos) return false;
                string name = code.substr(i + 1, j - i - 1);
                if (name.empty() || name.size() > 9) return false;
                for (char c : name) if (!isupper((unsigned char)c)) return false;
                st.push_back(name);
                i = j + 1;
            } else {
                if (st.empty()) return false;      // plain text outside any tag
                i++;
            }
        }
        return st.empty();
    }
};
// ---- tests ----
int main() {
    bool good = true;
    auto check = [&](string s, bool exp) {
        bool got = Solution().isValid(s);
        if (got != exp) { good = false; printf("FAIL 591 on %s got %d\n", s.c_str(), got); }
    };
    check("<DIV>This is the first line <![CDATA[<div>]]></DIV>", true);
    check("<DIV>>>  ![cdata[]] <![CDATA[<div>]>]]>]]>>]</DIV>", true);
    check("<A>  <B> </A>   </B>", false);
    // extra cases from the rules
    check("<DIV>  div tag is not closed  <DIV>", false);
    check("<DIV>  unmatched <  </DIV>", false);
    check("<DIV> closed tags with invalid tag name  <b>123</b> </DIV>", false);
    check("<DIV> unmatched tags with invalid tag name  </1234567890> and <CDATA[[]]>  </DIV>", false);
    check("<DIV>  unmatched start tag <B>  and unmatched end tag </C>  </DIV>", false);
    check("<A></A><B></B>", false);
    check("<![CDATA[wahaha]]]><![CDATA[]> wahaha]]>", false);
    check("<AAAAAAAAAA></AAAAAAAAAA>", false);
    check("<A></A>", true);
    check("<A><B></B></A>", true);
    if (good) puts("OK 591");
}
