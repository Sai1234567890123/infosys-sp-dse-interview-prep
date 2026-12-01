// LC 3159 Find Occurrences of an Element in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> occurrencesOfElement(vector<int>& nums, vector<int>& queries, int x) {
        vector<int> pos;                        // pos[j] = index of the (j+1)-th occurrence of x
        for (int i = 0; i < (int)nums.size(); i++) if (nums[i] == x) pos.push_back(i);
        vector<int> res;
        for (int q : queries) res.push_back(q <= (int)pos.size() ? pos[q - 1] : -1);   // 1-based query
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> q, int x, vector<int> exp) { if (Solution().occurrencesOfElement(a, q, x) != exp) { ok = false; puts("FAIL 3159"); } };
    chk({1,3,1,7}, {1,3,2,4}, 1, {0,-1,2,-1}); chk({1,2,3}, {10}, 5, {-1});
    if (ok) puts("OK 3159");
}
