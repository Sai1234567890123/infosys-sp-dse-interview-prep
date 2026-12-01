// LC 187 Repeated DNA Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        unordered_map<string, int> seen;               // count of each 10-letter window
        vector<string> res;
        for (int i = 0; i + 10 <= (int)s.size(); i++) {
            string w = s.substr(i, 10);
            if (++seen[w] == 2) res.push_back(w);      // add exactly once, when seen the 2nd time
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, vector<string> e) {
        auto r = Solution().findRepeatedDnaSequences(s); sort(r.begin(), r.end()); sort(e.begin(), e.end());
        if (r != e) ok = false, cout << "FAIL 187 ex\n";
    };
    chk("AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT", {"AAAAACCCCC","CCCCCAAAAA"}); chk("AAAAAAAAAAAAA", {"AAAAAAAAAA"});
    chk("ACGT", {});
    if (ok) cout << "OK 187\n";
}
