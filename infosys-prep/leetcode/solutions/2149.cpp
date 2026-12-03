// LC 2149 Rearrange Array Elements by Sign
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {
        vector<int> res(nums.size());
        int pos = 0, neg = 1;               // next even slot for positives, next odd slot for negatives
        for (int x : nums) {
            if (x > 0) { res[pos] = x; pos += 2; }
            else       { res[neg] = x; neg += 2; }
        }
        return res;                         // relative order kept because we scan left to right
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<int> a = {3,1,-2,-5,2,-4}, b = {-1,1};
    if (Solution().rearrangeArray(a) != vector<int>{3,-2,1,-5,2,-4}) { ok = false; cout << "FAIL 2149 ex1\n"; }
    if (Solution().rearrangeArray(b) != vector<int>{1,-1}) { ok = false; cout << "FAIL 2149 ex2\n"; }
    if (ok) cout << "OK 2149\n";
}
