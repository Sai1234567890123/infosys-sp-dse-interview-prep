// LC 3101 Count Alternating Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countAlternatingSubarrays(vector<int>& nums) {
        long long ans = 0, len = 0;   // len = longest alternating run ending at i
        for (int i = 0; i < (int)nums.size(); i++) {
            len = (i > 0 && nums[i] != nums[i - 1]) ? len + 1 : 1;
            ans += len;               // that many alternating subarrays end at i
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        bool good = true; for (int t = i + 1; t <= j; t++) if (a[t] == a[t - 1]) good = false;
        c += good;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{0,1,1,1}; ok &= Solution().countAlternatingSubarrays(a) == 5; }
    { vector<int> a{1,0,1,0}; ok &= Solution().countAlternatingSubarrays(a) == 10; }
    mt19937 rng(11);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 2;
        if (Solution().countAlternatingSubarrays(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3101" : "FAIL 3101") << "\n";
}
