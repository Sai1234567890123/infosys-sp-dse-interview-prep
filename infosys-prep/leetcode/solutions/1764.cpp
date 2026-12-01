// LC 1764 Form Array by Concatenating Subarrays of Another Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canChoose(vector<vector<int>>& groups, vector<int>& nums) {
        int pos = 0, n = nums.size();
        for (auto& g : groups) {
            int m = g.size();
            bool found = false;
            // earliest match is always best: it leaves the most room for later groups
            for (; pos + m <= n; pos++) {
                if (equal(g.begin(), g.end(), nums.begin() + pos)) { pos += m; found = true; break; }
            }
            if (!found) return false;
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,-1,-1},{3,-2,0}}; vector<int> a{1,-1,0,1,-1,-1,3,-2,0}; if (Solution().canChoose(g, a) != true) { ok = false; cout << "FAIL 1764 ex1\n"; } }
    { vector<vector<int>> g{{10,-2},{1,2,3,4}}; vector<int> a{1,2,3,4,10,-2}; if (Solution().canChoose(g, a) != false) { ok = false; cout << "FAIL 1764 ex2\n"; } }
    { vector<vector<int>> g{{1,2,3},{3,4}}; vector<int> a{7,7,1,2,3,4,7,7}; if (Solution().canChoose(g, a) != false) { ok = false; cout << "FAIL 1764 ex3\n"; } }
    if (ok) cout << "OK 1764\n";
}
