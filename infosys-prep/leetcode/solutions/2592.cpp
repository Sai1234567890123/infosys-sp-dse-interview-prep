// LC 2592 Maximize Greatness of an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximizeGreatness(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int matched = 0;                     // pointer to the smallest original value not yet beaten
        for (int x : nums)                   // try each value, smallest first, as a "beater"
            if (x > nums[matched]) matched++; // beat the smallest unbeaten value
        return matched;
    }
};
// ---- tests ----
int brute(vector<int> a) { vector<int> p = a; sort(p.begin(), p.end()); int best = 0;
    do { int c = 0; for (size_t i = 0; i < a.size(); i++) c += p[i] > a[i]; best = max(best, c); } while (next_permutation(p.begin(), p.end()));
    return best; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,3,5,2,1,3,1},{1,2,3,4}}; vector<int> out = {4,3};
    for (int i = 0; i < 2; i++) if (Solution().maximizeGreatness(in[i]) != out[i]) { ok = false; cout << "FAIL 2592 ex" << i + 1 << "\n"; }
    mt19937 rng(27);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 7 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 5;
        vector<int> c = a;
        if (Solution().maximizeGreatness(c) != brute(a)) { ok = false; cout << "FAIL 2592 brute\n"; }
    }
    if (ok) cout << "OK 2592\n";
}
