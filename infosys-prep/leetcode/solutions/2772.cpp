// LC 2772 Apply Operations to Make All Array Elements Equal to Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> diff(n + 1, 0);   // difference array of "amount subtracted so far"
        long long cur = 0;                  // total subtracted at index i
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            long long need = nums[i] - cur; // leftmost remaining element can only be fixed by windows starting here
            if (need < 0) return false;     // already subtracted too much
            if (need > 0) {
                if (i + k > n) return false;   // window would run off the end
                cur += need;
                diff[i + k] -= need;
            }
        }
        return true;
    }
};
// ---- tests ----
bool brute(vector<int> a, int k) {
    // greedy-free brute: try all counts of operations per start (small values)
    int n = a.size();
    function<bool(int)> rec = [&](int i) -> bool {
        if (i == n) return true;
        if (a[i] == 0) return rec(i + 1);
        if (i + k > n) return false;
        for (int t = 0; t < k; t++) if (a[i+t] <= 0) return false;
        for (int t = 0; t < k; t++) a[i+t]--;
        bool r = rec(i);
        for (int t = 0; t < k; t++) a[i+t]++;
        return r;
    };
    return rec(0);
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, bool e) { if (Solution().checkArray(a, k) != e) ok = false, cout << "FAIL 2772 ex\n"; };
    chk({2,2,3,1,1,0}, 3, true); chk({1,3,1,1}, 2, false);
    mt19937 rng(11);
    for (int t = 0; t < 400; t++) {
        int n = rng()%7+1, k = rng()%n+1; vector<int> a(n); for (auto& x : a) x = rng()%3;
        if (Solution().checkArray(a, k) != brute(a, k)) { ok = false; cout << "FAIL 2772 brute\n"; break; }
    }
    if (ok) cout << "OK 2772\n";
}
