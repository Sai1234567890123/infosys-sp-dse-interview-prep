// LC 1014 Best Sightseeing Pair
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScoreSightseeingPair(vector<int>& values) {
        // score = (values[i] + i) + (values[j] - j): keep the best left part seen so far
        int bestLeft = values[0] + 0;
        int ans = INT_MIN;
        for (int j = 1; j < (int)values.size(); j++) {
            ans = max(ans, bestLeft + values[j] - j);
            bestLeft = max(bestLeft, values[j] + j);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{8,1,5,2,6}; ok &= Solution().maxScoreSightseeingPair(a) == 11; }
    { vector<int> a{1,2}; ok &= Solution().maxScoreSightseeingPair(a) == 2; }
    mt19937 rng(19);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 15;
        int want = INT_MIN;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) want = max(want, a[i] + a[j] + i - j);
        if (Solution().maxScoreSightseeingPair(a) != want) ok = false;
    }
    cout << (ok ? "OK 1014" : "FAIL 1014") << "\n";
}
