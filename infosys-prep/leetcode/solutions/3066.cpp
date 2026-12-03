// LC 3066 Minimum Operations to Exceed Threshold Value II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long long, vector<long long>, greater<long long>> pq(nums.begin(), nums.end());
        int ops = 0;
        while (pq.size() >= 2 && pq.top() < k) {    // the smallest is still too small
            long long x = pq.top(); pq.pop();
            long long y = pq.top(); pq.pop();
            pq.push(min(x, y) * 2 + max(x, y));     // can exceed int, so long long
            ops++;
        }
        return ops;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,11,10,1,3}, b = {1,1,2,4,9};
    ok &= sol.minOperations(a, 10) == 2;
    ok &= sol.minOperations(b, 20) == 4;
    vector<int> c = {1000000000, 999999999}; ok &= sol.minOperations(c, 1000000000) == 1;
    puts(ok ? "OK 3066" : "FAIL 3066");
}
