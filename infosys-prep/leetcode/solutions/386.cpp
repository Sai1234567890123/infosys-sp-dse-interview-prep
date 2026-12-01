// LC 386 Lexicographical Numbers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> lexicalOrder(int n) {
        vector<int> res;
        int cur = 1;
        for (int i = 0; i < n; i++) {              // iterative preorder of the 10-ary digit tree
            res.push_back(cur);
            if ((long long)cur * 10 <= n) cur *= 10;          // go to first child
            else {
                while (cur % 10 == 9 || cur + 1 > n) cur /= 10; // climb up while no next sibling
                cur++;                                          // next sibling
            }
        }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.lexicalOrder(13) == vector<int>({1,10,11,12,13,2,3,4,5,6,7,8,9});
    ok &= sol.lexicalOrder(2) == vector<int>({1,2});
    for (int n = 1; n <= 1200 && ok; n++) {
        vector<string> s; for (int i = 1; i <= n; i++) s.push_back(to_string(i)); sort(s.begin(), s.end());
        vector<int> e; for (auto& x : s) e.push_back(stoi(x));
        if (sol.lexicalOrder(n) != e) ok = false;
    }
    ok &= (int)sol.lexicalOrder(50000).size() == 50000;
    puts(ok ? "OK 386" : "FAIL 386");
}
