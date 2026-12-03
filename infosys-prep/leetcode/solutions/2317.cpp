// LC 2317 Maximum XOR After Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumXOR(vector<int>& nums) {
        // nums[i] AND (nums[i] XOR x) can turn off any chosen bits of nums[i], never turn bits on.
        // A bit can appear in the final XOR iff some number has it: keep it in exactly one number.
        int res = 0;
        for (int x : nums) res |= x;
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {3,2,4,6}, b = {1,2,3,9,2};
    ok &= sol.maximumXOR(a) == 7;
    ok &= sol.maximumXOR(b) == 11;
    mt19937 rng(23);
    for (int t = 0; t < 300 && ok; t++) {   // brute: try every submask choice for each number
        int n = rng() % 3 + 1; vector<int> v(n); for (int& x : v) x = rng() % 16;
        int best = 0;
        function<void(int,int)> go = [&](int i, int acc) {
            if (i == n) { best = max(best, acc); return; }
            for (int s = v[i]; ; s = (s - 1) & v[i]) { go(i + 1, acc ^ s); if (s == 0) break; }
        };
        go(0, 0);
        if (sol.maximumXOR(v) != best) ok = false;
    }
    puts(ok ? "OK 2317" : "FAIL 2317");
}
