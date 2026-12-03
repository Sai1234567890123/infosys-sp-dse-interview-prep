// LC 2364 Count Number of Bad Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countBadPairs(vector<int>& nums) {
        // good pair: j - i == nums[j] - nums[i]  <=>  nums[i] - i == nums[j] - j
        unordered_map<int, long long> seen;   // key = nums[i] - i
        long long n = nums.size(), good = 0;
        for (int j = 0; j < n; j++) {
            int key = nums[j] - j;
            good += seen[key];                // every earlier index with the same key forms a good pair
            seen[key]++;
        }
        return n * (n - 1) / 2 - good;        // bad = all pairs - good pairs
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    long long c = 0;
    for (int i = 0; i < (int)a.size(); i++) for (int j = i + 1; j < (int)a.size(); j++) if (j - i != a[j] - a[i]) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{4,1,3,3}; ok &= Solution().countBadPairs(a) == 5; }
    { vector<int> a{1,2,3,4,5}; ok &= Solution().countBadPairs(a) == 0; }
    mt19937 rng(2364);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = 1 + i + (int)(rng() % 3);   // makes good pairs common
        if (Solution().countBadPairs(a) != brute(a)) { ok = false; cout << "FAIL 2364 brute\n"; }
    }
    cout << (ok ? "OK 2364" : "FAIL 2364") << "\n";
}
