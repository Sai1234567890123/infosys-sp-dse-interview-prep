// LC 421 Maximum XOR of Two Numbers in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaximumXOR(vector<int>& nums) {
        int ans = 0, mask = 0;
        // fix the answer one bit at a time, from the highest bit down
        for (int b = 30; b >= 0; b--) {
            mask |= 1 << b;                          // keep only bits b..30
            unordered_set<int> pre;
            pre.reserve(nums.size() * 2);
            for (int x : nums) pre.insert(x & mask);
            int want = ans | (1 << b);               // can we also get bit b set?
            for (int p : pre)
                if (pre.count(p ^ want)) { ans = want; break; }   // a ^ b = want  <=>  b = a ^ want
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int want, const char* tag) {
        int r = Solution().findMaximumXOR(a);
        if (r != want) { ok = false; cout << "FAIL 421 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({3,10,5,25,2,8}, 28, "ex1");
    chk({14,70,53,83,49,91,36,80,92,51,66,70}, 127, "ex2");
    chk({0}, 0, "single");
    chk({INT_MAX, 0}, INT_MAX, "max");
    mt19937 rng(19);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 30;
        vector<int> a(n);
        int lim = (it % 2) ? 64 : INT_MAX;
        for (auto& x : a) x = rng() % ((unsigned)lim + 1u);
        int b = 0;
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) b = max(b, a[i] ^ a[j]);
        chk(a, b, "brute");
    }
    cout << (ok ? "OK 421" : "FAIL 421") << "\n";
}
