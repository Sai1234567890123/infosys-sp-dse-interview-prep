// LC 2216 Minimum Deletions to Make Array Beautiful
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDeletion(vector<int>& nums) {
        int n = nums.size(), del = 0;
        for (int i = 0; i + 1 < n; i++) {
            // after `del` deletions, nums[i] sits at new index i - del
            if ((i - del) % 2 == 0 && nums[i] == nums[i + 1])
                del++;                      // delete nums[i]; the next element shifts into this even slot
        }
        if ((n - del) % 2 == 1) del++;      // final length must be even: drop the last element
        return del;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,1,2,3,5}; ok &= Solution().minDeletion(a) == 1; }
    { vector<int> a{1,1,2,2,3,3}; ok &= Solution().minDeletion(a) == 2; }
    mt19937 rng(67);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& v : a) v = rng() % 3;
        int want = n;
        for (int mask = 0; mask < (1 << n); mask++) {     // mask = kept elements
            vector<int> b; for (int i = 0; i < n; i++) if (mask >> i & 1) b.push_back(a[i]);
            bool good = b.size() % 2 == 0;
            for (size_t i = 0; i + 1 < b.size() && good; i += 2) if (b[i] == b[i + 1]) good = false;
            if (good) want = min(want, n - (int)b.size());
        }
        if (Solution().minDeletion(a) != want) ok = false;
    }
    cout << (ok ? "OK 2216" : "FAIL 2216") << "\n";
}
