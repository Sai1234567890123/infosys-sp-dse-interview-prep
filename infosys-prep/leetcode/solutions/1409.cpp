// LC 1409 Queries on a Permutation With Key
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> processQueries(vector<int>& queries, int m) {
        vector<int> P(m);
        iota(P.begin(), P.end(), 1);          // P = [1, 2, ..., m]
        vector<int> res;
        for (int q : queries) {
            int pos = find(P.begin(), P.end(), q) - P.begin();
            res.push_back(pos);
            // move q to the front: shift P[0..pos-1] one step right
            rotate(P.begin(), P.begin() + pos, P.begin() + pos + 1);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<int> a = {3,1,2,1}, b = {4,1,2,2}, c = {7,5,5,8,3};
    if (Solution().processQueries(a, 5) != vector<int>{2,1,2,1}) { ok = false; cout << "FAIL 1409 ex1\n"; }
    if (Solution().processQueries(b, 4) != vector<int>{3,1,2,0}) { ok = false; cout << "FAIL 1409 ex2\n"; }
    if (Solution().processQueries(c, 8) != vector<int>{6,5,0,7,5}) { ok = false; cout << "FAIL 1409 ex3\n"; }
    if (ok) cout << "OK 1409\n";
}
