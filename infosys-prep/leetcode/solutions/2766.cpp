// LC 2766 Relocate Marbles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> relocateMarbles(vector<int>& nums, vector<int>& moveFrom, vector<int>& moveTo) {
        set<int> occ(nums.begin(), nums.end());     // only "occupied or not" matters, not how many
        for (size_t i = 0; i < moveFrom.size(); i++) {
            occ.erase(moveFrom[i]);                  // erase first: moveFrom may equal moveTo
            occ.insert(moveTo[i]);
        }
        return vector<int>(occ.begin(), occ.end()); // set is already sorted
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> n1 = {1,6,7,8}, f1 = {1,7,2}, t1 = {2,9,5}, n2 = {1,1,3,3}, f2 = {1,3}, t2 = {2,2};
    ok &= sol.relocateMarbles(n1, f1, t1) == vector<int>({5,6,8,9});
    ok &= sol.relocateMarbles(n2, f2, t2) == vector<int>({2});
    mt19937 rng(21);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1, m = rng() % 6 + 1; vector<int> v(n); for (int& x : v) x = rng() % 6 + 1;
        vector<int> cur = v, f, to;
        for (int i = 0; i < m; i++) {      // pick an occupied source so the move is legal
            int a = cur[rng() % cur.size()], b = rng() % 6 + 1;
            for (int& x : cur) if (x == a) x = b;
            f.push_back(a); to.push_back(b);
        }
        sort(cur.begin(), cur.end()); cur.erase(unique(cur.begin(), cur.end()), cur.end());
        if (sol.relocateMarbles(v, f, to) != cur) ok = false;
    }
    puts(ok ? "OK 2766" : "FAIL 2766");
}
