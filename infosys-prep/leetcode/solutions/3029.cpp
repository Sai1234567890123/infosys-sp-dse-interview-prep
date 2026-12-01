// LC 3029 Minimum Time to Revert Word to Initial State I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTimeToInitialState(string word, int k) {
        int n = word.size();
        for (int t = 1;; t++) {
            int cut = t * k;                      // characters removed from the front so far
            if (cut >= n) return t;               // whole word replaced: we can append anything
            // the original suffix word[cut..] is now at the front; it must match a prefix of word
            if (word.compare(cut, n - cut, word, 0, n - cut) == 0) return t;
        }
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.minimumTimeToInitialState("abacaba", 3) == 2;
    ok &= sol.minimumTimeToInitialState("abacaba", 4) == 1;
    ok &= sol.minimumTimeToInitialState("abcbabcd", 2) == 4;
    puts(ok ? "OK 3029" : "FAIL 3029");
}
