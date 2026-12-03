// LC 893 Groups of Special-Equivalent Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSpecialEquivGroups(vector<string>& words) {
        set<string> keys;
        for (auto &w : words) {
            string ev, od;
            for (size_t i = 0; i < w.size(); i++) (i % 2 ? od : ev) += w[i];
            sort(ev.begin(), ev.end());                 // even positions can be freely permuted
            sort(od.begin(), od.end());                 // so can odd positions
            keys.insert(ev + "|" + od);                 // canonical form of the group
        }
        return keys.size();
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> w{"abcd","cdab","cbad","xyzz","zzxy","zzyx"}; ok &= Solution().numSpecialEquivGroups(w) == 3; }
    { vector<string> w{"abc","acb","bac","bca","cab","cba"}; ok &= Solution().numSpecialEquivGroups(w) == 3; }
    cout << (ok ? "OK 893" : "FAIL 893") << endl;
}
