// LC 665 Non-decreasing Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkPossibility(vector<int>& nums) {
        int changes = 0;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] >= nums[i - 1]) continue;
            if (++changes > 1) return false;
            // prefer lowering nums[i-1] (keeps later values easy); if that breaks nums[i-2], raise nums[i]
            if (i >= 2 && nums[i - 2] > nums[i]) nums[i] = nums[i - 1];
            else nums[i - 1] = nums[i];
        }
        return true;
    }
};
// ---- tests ----
bool brute(vector<int> a) {
    auto sorted_ = [](vector<int>& v) { return is_sorted(v.begin(), v.end()); };
    if (sorted_(a)) return true;
    set<int> cand(a.begin(), a.end()); cand.insert(-1000); cand.insert(1000);
    for (int i = 0; i < (int)a.size(); i++) { int keep = a[i]; for (int c : cand) { a[i] = c; if (sorted_(a)) return true; } a[i] = keep; }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{4,2,3}; ok &= Solution().checkPossibility(a) == true; }
    { vector<int> a{4,2,1}; ok &= Solution().checkPossibility(a) == false; }
    if (!ok) cout << "FAIL 665 examples\n";
    mt19937 rng(665);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        vector<int> b = a;
        if (Solution().checkPossibility(b) != brute(a)) { ok = false; cout << "FAIL 665 brute\n"; }
    }
    cout << (ok ? "OK 665" : "FAIL 665") << "\n";
}
