// LC 775 Global and Local Inversions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isIdealPermutation(vector<int>& nums) {
        // Every local inversion is global, so equality means "no non-adjacent inversion".
        // For a permutation of 0..n-1 that holds exactly when each value is at most one step from home.
        for (int i = 0; i < (int)nums.size(); i++)
            if (abs(nums[i] - i) > 1) return false;
        return true;
    }
};
// ---- tests ----
bool brute(const vector<int>& a) {
    int n = a.size(); long long g = 0, l = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) g += a[i] > a[j];
    for (int i = 0; i + 1 < n; i++) l += a[i] > a[i + 1];
    return g == l;
}
int main() {
    bool ok = true;
    { vector<int> a{1,0,2}; ok &= Solution().isIdealPermutation(a) == true; }
    { vector<int> a{1,2,0}; ok &= Solution().isIdealPermutation(a) == false; }
    mt19937 rng(37);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); iota(a.begin(), a.end(), 0);
        if (rng() % 2) shuffle(a.begin(), a.end(), rng);
        else for (int i = 0; i + 1 < n; i++) if (rng() % 2) { swap(a[i], a[i + 1]); i++; }   // often ideal
        if (Solution().isIdealPermutation(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 775" : "FAIL 775") << "\n";
}
