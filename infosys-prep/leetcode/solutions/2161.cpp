// LC 2161 Partition Array According to Given Pivot
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        vector<int> res;
        res.reserve(nums.size());
        for (int x : nums) if (x < pivot) res.push_back(x);   // smaller, original order
        for (int x : nums) if (x == pivot) res.push_back(x);  // equal ones in the middle
        for (int x : nums) if (x > pivot) res.push_back(x);   // larger, original order
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{9,12,5,10,14,3,10}; if (Solution().pivotArray(a, 10) != vector<int>{9,5,3,10,10,12,14}) { ok = false; cout << "FAIL 2161 ex1\n"; } }
    { vector<int> a{-3,4,3,2}; if (Solution().pivotArray(a, 2) != vector<int>{-3,2,4,3}) { ok = false; cout << "FAIL 2161 ex2\n"; } }
    if (ok) cout << "OK 2161\n";
}
