// LC 831 Masking Personal Information
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string maskPII(string s) {
        size_t at = s.find('@');
        if (at != string::npos) {                       // email
            for (auto& c : s) c = tolower(c);
            return s.substr(0, 1) + "*****" + s.substr(at - 1); // first char, 5 stars, last char of name + rest
        }
        string d;                                       // phone: keep digits only
        for (char c : s) if (isdigit(c)) d += c;
        string local = "***-***-" + d.substr(d.size() - 4);
        int cc = d.size() - 10;                         // country code length 0..3
        if (cc == 0) return local;
        return "+" + string(cc, '*') + "-" + local;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, string e) { if (Solution().maskPII(s) != e) ok = false, cout << "FAIL 831 " << s << "\n"; };
    chk("LeetCode@LeetCode.com", "l*****e@leetcode.com"); chk("AB@qq.com", "a*****b@qq.com"); chk("1(234)567-890", "***-***-7890");
    if (ok) cout << "OK 831\n";
}
