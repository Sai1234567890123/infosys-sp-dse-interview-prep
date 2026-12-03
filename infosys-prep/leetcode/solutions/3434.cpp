// LC 3434 Maximum Frequency After Subarray Operation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        int base = 0;
        for (int x : nums) base += (x == k);          // k's outside the chosen subarray stay k
        int bestGain = 0;
        // If the subarray turns value v into k: inside it every v gains +1, every k loses 1.
        for (int v = 1; v <= 50; v++) {
            if (v == k) continue;
            int cur = 0;                               // Kadane on +1 (x==v) / -1 (x==k)
            for (int x : nums) {
                if (x == v) cur++;
                else if (x == k) cur--;
                cur = max(cur, 0);                     // start a fresh subarray
                bestGain = max(bestGain, cur);
            }
        }
        return base + bestGain;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++)
            for (int x = -50; x <= 50; x++) {
                int c = 0;
                for (int i = 0; i < n; i++) c += ((i >= l && i <= r) ? a[i] + x : a[i]) == k;
                best = max(best, c);
            }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5,6}; ok &= Solution().maxFrequency(a, 1) == 2; }
    { vector<int> a{10,2,3,4,5,5,4,3,2,2}; ok &= Solution().maxFrequency(a, 10) == 4; }
    mt19937 rng(5);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 8, mx = 1 + rng() % 4;
        vector<int> a(n); for (auto &x : a) x = 1 + rng() % mx;
        int k = 1 + rng() % mx;
        if (Solution().maxFrequency(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3434" : "FAIL 3434") << "\n";
}
