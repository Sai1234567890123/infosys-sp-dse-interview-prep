// LC 1701 Average Waiting Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double averageWaitingTime(vector<vector<int>>& customers) {
        long long t = 0, total = 0;                // t = time the chef becomes free
        for (auto& c : customers) {
            t = max(t, (long long)c[0]) + c[1];    // start when both chef and customer are ready
            total += t - c[0];                     // wait = finish time - arrival
        }
        return (double)total / customers.size();
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> c{{1,2},{2,5},{4,3}}; ok &= fabs(Solution().averageWaitingTime(c) - 5.0) < 1e-5; }
    { vector<vector<int>> c{{5,2},{5,4},{10,3},{20,1}}; ok &= fabs(Solution().averageWaitingTime(c) - 3.25) < 1e-5; }
    cout << (ok ? "OK 1701" : "FAIL 1701") << "\n";
}
