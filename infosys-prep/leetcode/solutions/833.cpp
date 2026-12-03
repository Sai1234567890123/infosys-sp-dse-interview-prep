// LC 833 Find And Replace in String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string findReplaceString(string s, vector<int>& indices, vector<string>& sources, vector<string>& targets) {
        int n = s.size();
        vector<int> op(n, -1);                          // op[i] = operation that matches at position i
        for (int i = 0; i < (int)indices.size(); i++)
            if (s.compare(indices[i], sources[i].size(), sources[i]) == 0) op[indices[i]] = i;
        string res;
        for (int i = 0; i < n; ) {
            if (op[i] >= 0) {                           // replace and jump over the source text
                res += targets[op[i]];
                i += sources[op[i]].size();
            } else res += s[i++];
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> ix{0,2}; vector<string> so{"a","cd"}, ta{"eee","ffff"}; ok &= Solution().findReplaceString("abcd", ix, so, ta) == "eeebffff"; }
    { vector<int> ix{0,2}; vector<string> so{"ab","ec"}, ta{"eee","ffff"}; ok &= Solution().findReplaceString("abcd", ix, so, ta) == "eeecd"; }
    cout << (ok ? "OK 833" : "FAIL 833") << endl;
}
