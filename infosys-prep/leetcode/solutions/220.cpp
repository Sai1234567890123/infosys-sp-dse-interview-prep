// LC 220 Contains Duplicate III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff, int valueDiff) {
        long long w = (long long)valueDiff + 1;          // bucket width
        auto id = [&](long long x) { return x >= 0 ? x / w : (x + 1) / w - 1; };   // floor division
        unordered_map<long long, long long> bucket;     // bucket id -> the one value in the window there
        for (int i = 0; i < (int)nums.size(); i++) {
            long long x = nums[i], b = id(x);
            if (bucket.count(b)) return true;           // same bucket: difference <= valueDiff
            if (bucket.count(b - 1) && x - bucket[b - 1] <= valueDiff) return true;
            if (bucket.count(b + 1) && bucket[b + 1] - x <= valueDiff) return true;
            bucket[b] = x;
            if (i >= indexDiff) bucket.erase(id(nums[i - indexDiff]));   // keep only the last indexDiff values
        }
        return false;
    }
};
// ---- tests ----
bool brute(const vector<int>& a, int k, int t) {
    for (int i = 0; i < (int)a.size(); i++) for (int j = i + 1; j < (int)a.size() && j - i <= k; j++)
        if (llabs((long long)a[i] - a[j]) <= t) return true;
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,1}; ok &= Solution().containsNearbyAlmostDuplicate(a, 3, 0) == true; }
    { vector<int> a{1,5,9,1,5,9}; ok &= Solution().containsNearbyAlmostDuplicate(a, 2, 3) == false; }
    { vector<int> a{-1000000000, 1000000000}; ok &= Solution().containsNearbyAlmostDuplicate(a, 1, 1000000000) == false; }
    { vector<int> a{INT_MIN + 1, INT_MAX}; ok &= Solution().containsNearbyAlmostDuplicate(a, 1, 1000000000) == false; }
    mt19937 rng(15);
    for (int it = 0; it < 2000 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 41) - 20;
        int k = 1 + rng() % n, t = rng() % 6;
        if (Solution().containsNearbyAlmostDuplicate(a, k, t) != brute(a, k, t)) ok = false;
    }
    cout << (ok ? "OK 220" : "FAIL 220") << "\n";
}
