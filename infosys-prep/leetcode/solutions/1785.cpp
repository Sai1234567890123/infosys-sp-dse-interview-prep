// LC 1785 Minimum Elements to Add to Form a Given Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minElements(vector<int>& nums, int limit, int goal) {
        long long sum = accumulate(nums.begin(), nums.end(), 0LL);   // can reach 1e11: use long long
        long long diff = llabs(goal - sum);
        return (diff + limit - 1) / limit;    // each added element covers at most 'limit'
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int l, int g, int exp) { int r = Solution().minElements(v, l, g); if (r != exp) { ok = false; printf("FAIL 1785 got %d exp %d\n", r, exp); } };
    chk({1,-1,1}, 3, -4, 2); chk({1,-10,9,1}, 100, 0, 1);
    if (ok) puts("OK 1785");
}
