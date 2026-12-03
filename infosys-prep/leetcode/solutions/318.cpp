// LC 318 Maximum Product of Word Lengths
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProduct(vector<string>& words) {
        int n = words.size();
        vector<int> mask(n, 0);                     // bit c set if letter 'a'+c appears
        for (int i = 0; i < n; i++)
            for (char ch : words[i]) mask[i] |= 1 << (ch - 'a');
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if ((mask[i] & mask[j]) == 0)       // no common letter in O(1)
                    best = max(best, (int)(words[i].size() * words[j].size()));
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<string> a = {"abcw","baz","foo","bar","xtfn","abcdef"}, b = {"a","ab","abc","d","cd","bcd","abcd"}, c = {"a","aa","aaa","aaaa"};
    ok &= sol.maxProduct(a) == 16;
    ok &= sol.maxProduct(b) == 4;
    ok &= sol.maxProduct(c) == 0;
    puts(ok ? "OK 318" : "FAIL 318");
}
