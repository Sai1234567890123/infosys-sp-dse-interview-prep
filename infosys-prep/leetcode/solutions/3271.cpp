// LC 3271 Hash Divided String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string stringHash(string s, int k) {
        string res;
        for (int i = 0; i < (int)s.size(); i += k) {    // one block of length k at a time
            int sum = 0;
            for (int j = i; j < i + k; j++) sum += s[j] - 'a';
            res += char('a' + sum % 26);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().stringHash("abcd", 2) == "bf";
    ok &= Solution().stringHash("mxz", 3) == "i";
    cout << (ok ? "OK 3271" : "FAIL 3271") << "\n";
}
