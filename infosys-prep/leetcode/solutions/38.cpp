// LC 38 Count and Say
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string countAndSay(int n) {
        string cur = "1";
        for (int k = 2; k <= n; k++) {
            string nxt;
            for (int i = 0; i < (int)cur.size();) {
                int j = i;
                while (j < (int)cur.size() && cur[j] == cur[i]) j++;   // run cur[i..j-1]
                nxt += to_string(j - i) + cur[i];                       // "count" then "digit"
                i = j;
            }
            cur = nxt;
        }
        return cur;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.countAndSay(4) == "1211";
    ok &= sol.countAndSay(1) == "1";
    ok &= sol.countAndSay(5) == "111221";
    ok &= sol.countAndSay(6) == "312211";
    puts(ok ? "OK 38" : "FAIL 38");
}
