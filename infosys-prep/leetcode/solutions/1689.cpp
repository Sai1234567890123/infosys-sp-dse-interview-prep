// LC 1689 Partitioning Into Minimum Number Of Deci-Binary Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPartitions(string n) {
        // each deci-binary number adds at most 1 to any digit, so we need (max digit) of them
        return *max_element(n.begin(), n.end()) - '0';
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().minPartitions(s); if (r != exp) { ok = false; printf("FAIL 1689 %s got %d exp %d\n", s.c_str(), r, exp); } };
    chk("32", 3); chk("82734", 8); chk("27346209830709182346", 9);
    if (ok) puts("OK 1689");
}
