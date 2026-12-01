// LC 1346 Check If N and Its Double Exist
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkIfExist(vector<int>& arr) {
        unordered_set<int> seen;
        for (int x : arr) {
            // pair with an earlier element that is double x, or half of x
            if (seen.count(2 * x) || (x % 2 == 0 && seen.count(x / 2))) return true;
            seen.insert(x);
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<vector<int>,bool>> ex = {{{10,2,5,3},true},{{3,1,7,11},false},{{0,0},true},{{0,1},false},{{-2,-1},true}};
    for (auto& [v, e] : ex) if (Solution().checkIfExist(v) != e) { ok = false; printf("FAIL 1346 example\n"); }
    if (ok) printf("OK 1346\n");
}
