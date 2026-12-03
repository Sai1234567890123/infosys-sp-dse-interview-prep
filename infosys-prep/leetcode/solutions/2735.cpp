// LC 2735 Collecting Chocolates
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(vector<int>& nums, int x) {
        int n = nums.size();
        vector<long long> best(nums.begin(), nums.end());   // best[i]: cheapest price seen for type i
        long long ans = accumulate(best.begin(), best.end(), 0LL);   // 0 rotations
        for (int s = 1; s < n; s++) {           // more than n-1 rotations never helps
            long long sum = (long long)s * x;
            for (int i = 0; i < n; i++) {
                best[i] = min(best[i], (long long)nums[(i + s) % n]);   // type i can now be bought at a price s steps away
                sum += best[i];
            }
            ans = min(ans, sum);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{20,1,15}; ok &= Solution().minCost(a, 5) == 13; }
    { vector<int> a{1,2,3}; ok &= Solution().minCost(a, 4) == 6; }
    cout << (ok ? "OK 2735" : "FAIL 2735") << "\n";
}
