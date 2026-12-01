// LC 2452 Words Within Two Edits of Dictionary
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> twoEditWords(vector<string>& queries, vector<string>& dictionary) {
        vector<string> res;
        for (const string &q : queries)
            for (const string &d : dictionary) {
                int diff = 0;                              // edits needed = Hamming distance
                for (size_t i = 0; i < q.size() && diff <= 2; i++) diff += q[i] != d[i];
                if (diff <= 2) { res.push_back(q); break; }  // one match is enough, keep query order
            }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> q{"word","note","ants","wood"}, d{"wood","joke","moat"};
      ok &= Solution().twoEditWords(q, d) == vector<string>{"word","note","wood"}; }
    { vector<string> q{"yes"}, d{"not"}; ok &= Solution().twoEditWords(q, d).empty(); }
    cout << (ok ? "OK 2452" : "FAIL 2452") << "\n";
}
