// LC 1793 Maximum Score of a Good Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumScore(vector<int>& nums, int k) {
        int n = nums.size(), i = k, j = k;
        int curMin = nums[k], best = nums[k];
        while (i > 0 || j < n - 1) {
            // grow toward the larger neighbour: it lowers the minimum as little as possible
            if (i == 0) j++;
            else if (j == n - 1) i--;
            else if (nums[i - 1] < nums[j + 1]) j++;
            else i--;
            curMin = min({curMin, nums[i], nums[j]});
            best = max(best, curMin * (j - i + 1));
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int i = 0; i <= k; i++) for (int j = k; j < n; j++) best = max(best, *min_element(a.begin() + i, a.begin() + j + 1) * (j - i + 1));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,3,7,4,5}; ok &= Solution().maximumScore(a, 3) == 15; }
    { vector<int> a{5,5,4,5,4,1,1,1}; ok &= Solution().maximumScore(a, 0) == 20; }
    if (!ok) { cout << "FAIL 1793 examples\n"; return 0; }
    mt19937 rng(149);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12, k = rng() % n; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        if (Solution().maximumScore(a, k) != brute(a, k)) { cout << "FAIL 1793 brute\n"; return 0; }
    }
    cout << "OK 1793\n";
}
