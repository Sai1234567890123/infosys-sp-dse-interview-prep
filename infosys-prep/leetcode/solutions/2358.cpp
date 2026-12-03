// LC 2358 Maximum Number of Groups Entering a Competition
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumGroups(vector<int>& grades) {
        // Sorted ascending, groups of sizes 1, 2, ..., g automatically have increasing sums,
        // so only the count n matters: largest g with 1 + 2 + ... + g <= n.
        long long n = grades.size(), g = 0;
        while ((g + 1) * (g + 2) / 2 <= n) g++;
        return (int)g;
    }
};
// ---- tests ----
int brute(vector<int>& a) {    // try every assignment of students to groups 0..g-1
    int n = a.size(), best = 0;
    for (int g = 1; g <= 3; g++) {
        int total = 1; for (int i = 0; i < n; i++) total *= g;
        for (int m = 0; m < total; m++) {
            vector<long long> sum(g, 0); vector<int> cnt(g, 0); int x = m;
            for (int i = 0; i < n; i++) { sum[x % g] += a[i]; cnt[x % g]++; x /= g; }
            bool good = cnt[0] > 0;
            for (int k = 0; k + 1 < g; k++) if (!(sum[k] < sum[k + 1] && cnt[k] < cnt[k + 1])) good = false;
            if (good) best = max(best, g);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{10,6,12,7,3,5}; ok &= Solution().maximumGroups(a) == 3; }
    { vector<int> a{8,8}; ok &= Solution().maximumGroups(a) == 1; }
    mt19937 rng(53);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        if (Solution().maximumGroups(a) != brute(a)) ok = false;
    }
    { vector<int> a(100000, 1); ok &= Solution().maximumGroups(a) == 446; }
    cout << (ok ? "OK 2358" : "FAIL 2358") << "\n";
}
