// LC 2279 Maximum Bags With Full Capacity of Rocks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumBags(vector<int>& capacity, vector<int>& rocks, int additionalRocks) {
        int n = capacity.size();
        vector<int> need(n);
        for (int i = 0; i < n; i++) need[i] = capacity[i] - rocks[i];   // rocks missing per bag
        sort(need.begin(), need.end());                                 // fill cheapest bags first
        int full = 0;
        for (int x : need) {
            if (x > additionalRocks) break;
            additionalRocks -= x;
            full++;
        }
        return full;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> c{2,3,4,5}, r{1,2,4,4}; ok &= Solution().maximumBags(c, r, 2) == 3; }
    { vector<int> c{10,2,2}, r{2,2,0}; ok &= Solution().maximumBags(c, r, 100) == 3; }
    cout << (ok ? "OK 2279" : "FAIL 2279") << "\n";
}
