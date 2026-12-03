// LC 2856 Minimum Array Length After Pair Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minLengthAfterRemovals(vector<int>& nums) {
        int n = nums.size(), mx = 0;
        // nums is sorted, so equal values form one run; find the longest run
        for (int i = 0, j = 0; i < n; i = j) {
            while (j < n && nums[j] == nums[i]) j++;
            mx = max(mx, j - i);
        }
        // a value appearing more than half the time can only be paired with the others
        if (2 * mx > n) return 2 * mx - n;
        return n % 2;                          // otherwise everything pairs up, maybe one left
    }
};
// ---- tests ----
map<vector<int>, int> memo;
int brute(vector<int> a) {   // try every removable pair (values differ)
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    int best = a.size();
    for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) if (a[i] < a[j]) {
        vector<int> b;
        for (size_t t = 0; t < a.size(); t++) if (t != i && t != j) b.push_back(a[t]);
        best = min(best, brute(b));
    }
    return memo[a] = best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int want, const char* tag) {
        int r = Solution().minLengthAfterRemovals(a);
        if (r != want) { ok = false; cout << "FAIL 2856 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({1,2,3,4}, 0, "ex1");
    chk({1,1,2,2,3,3}, 0, "ex2");
    chk({1000000000,1000000000}, 2, "ex3");
    chk({2,3,4,4,4}, 1, "ex4");
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9;
        vector<int> a(n); for (auto& x : a) x = 1 + rng() % 4;
        sort(a.begin(), a.end());
        chk(a, brute(a), "brute");
    }
    cout << (ok ? "OK 2856" : "FAIL 2856") << "\n";
}
