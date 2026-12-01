// LC 125 Valid Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPalindrome(string s) {
        int l = 0, r = (int)s.size() - 1;
        while (l < r) {
            if (!isalnum((unsigned char)s[l])) { l++; continue; }   // skip non letters/digits
            if (!isalnum((unsigned char)s[r])) { r--; continue; }
            if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])) return false;
            l++; r--;
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<string,bool>> ex = {{"A man, a plan, a canal: Panama",true},{"race a car",false},{" ",true},{"0P",false}};
    for (auto& [s, e] : ex) if (Solution().isPalindrome(s) != e) { ok = false; printf("FAIL 125 \"%s\"\n", s.c_str()); }
    if (ok) printf("OK 125\n");
}
