// LC 2567 Minimum Score by Changing Two Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        // low score becomes 0 for free (changed values copy an existing value),
        // so only shrink max - min: drop two from the ends in one of 3 ways
        return min({nums[n - 1] - nums[2],        // change the two smallest
                    nums[n - 3] - nums[0],        // change the two largest
                    nums[n - 2] - nums[1]});      // change one of each
    }
};
// ---- tests ----
int score(const vector<int>& a) {
    int hi = *max_element(a.begin(), a.end()) - *min_element(a.begin(), a.end()), lo = INT_MAX;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) lo = min(lo, abs(a[i] - a[j]));
    return hi + lo;
}
int brute(vector<int> a) {
    int n = a.size(), best = INT_MAX;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
        for (int x = 1; x <= 12; x++) for (int y = 1; y <= 12; y++) {
            auto b = a; b[i] = x; b[j] = y; best = min(best, score(b));
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,7,8,5}; ok &= Solution().minimizeSum(a) == 3; }
    { vector<int> a{1,4,3}; ok &= Solution().minimizeSum(a) == 0; }
    mt19937 rng(41);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 + rng() % 4; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 12;
        int b = brute(a);
        if (Solution().minimizeSum(a) != b) ok = false;
    }
    cout << (ok ? "OK 2567" : "FAIL 2567") << "\n";
}
