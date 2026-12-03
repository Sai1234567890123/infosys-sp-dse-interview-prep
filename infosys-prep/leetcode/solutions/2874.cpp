// LC 2874 Maximum Value of an Ordered Triplet II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumTripletValue(vector<int>& nums) {
        long long best = 0, maxI = 0, maxDiff = 0;   // maxI = max nums[i]; maxDiff = max nums[i]-nums[j] with i<j
        for (int x : nums) {
            best = max(best, maxDiff * x);           // x plays the role of nums[k]
            maxDiff = max(maxDiff, maxI - x);        // x plays the role of nums[j]
            maxI = max(maxI, (long long)x);          // x plays the role of nums[i]
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long b = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) b = max(b, (long long)(a[i] - a[j]) * a[k]);
    return b;
}
int main() {
    bool ok = true;
    { vector<int> a{12,6,1,2,7}; ok &= Solution().maximumTripletValue(a) == 77; }
    { vector<int> a{1,10,3,4,19}; ok &= Solution().maximumTripletValue(a) == 133; }
    { vector<int> a{1,2,3}; ok &= Solution().maximumTripletValue(a) == 0; }
    if (!ok) cout << "FAIL 2874 examples\n";
    mt19937 rng(2874);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        if (Solution().maximumTripletValue(a) != brute(a)) { ok = false; cout << "FAIL 2874 brute\n"; }
    }
    cout << (ok ? "OK 2874" : "FAIL 2874") << "\n";
}
