// LC 1913 Maximum Product Difference Between Two Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProductDifference(vector<int>& nums) {
        // need the two largest and the two smallest values (one pass)
        int big1 = 0, big2 = 0, small1 = INT_MAX, small2 = INT_MAX;
        for (int x : nums) {
            if (x > big1) { big2 = big1; big1 = x; }
            else if (x > big2) big2 = x;
            if (x < small1) { small2 = small1; small1 = x; }
            else if (x < small2) small2 = x;
        }
        return big1 * big2 - small1 * small2;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{5,6,2,7,4}; ok &= Solution().maxProductDifference(a) == 34; }
    { vector<int> a{4,2,5,9,7,4,8}; ok &= Solution().maxProductDifference(a) == 64; }
    cout << (ok ? "OK 1913" : "FAIL 1913") << "\n";
}
