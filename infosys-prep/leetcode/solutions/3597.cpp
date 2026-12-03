// LC 3597 Partition String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> partitionString(string s) {
        unordered_set<string> seen;
        vector<string> res;
        string cur;
        for (char c : s) {
            cur += c;                               // extend the current segment
            if (!seen.count(cur)) {                 // first time we see it: close the segment
                seen.insert(cur);
                res.push_back(cur);
                cur.clear();
            }
        }
        return res;                                 // a leftover (already seen) piece is dropped
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.partitionString("abbccccd") == vector<string>({"a","b","bc","c","cc","d"});
    ok &= sol.partitionString("aaaa") == vector<string>({"a","aa"});
    puts(ok ? "OK 3597" : "FAIL 3597");
}
