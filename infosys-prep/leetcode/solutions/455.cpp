// LC 455 Assign Cookies
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        int i = 0;                               // next (least greedy) child to satisfy
        for (int j = 0; j < (int)s.size() && i < (int)g.size(); j++)
            if (s[j] >= g[i]) i++;               // smallest cookie that fits goes to this child
        return i;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> g{1,2,3}, s{1,1}; ok &= Solution().findContentChildren(g, s) == 1; }
    { vector<int> g{1,2}, s{1,2,3}; ok &= Solution().findContentChildren(g, s) == 2; }
    cout << (ok ? "OK 455" : "FAIL 455") << "\n";
}
