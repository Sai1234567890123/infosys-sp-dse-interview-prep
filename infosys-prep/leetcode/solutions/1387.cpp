// LC 1387 Sort Integers by The Power Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<long long, int> memo;             // value -> steps to reach 1
    int power(long long x) {
        if (x == 1) return 0;
        auto it = memo.find(x);
        if (it != memo.end()) return it->second;
        int r = 1 + power(x % 2 == 0 ? x / 2 : 3 * x + 1);   // values can exceed int range, use long long
        return memo[x] = r;
    }
public:
    int getKth(int lo, int hi, int k) {
        vector<pair<int, int>> v;                   // (power, value): pair sort breaks ties by value
        for (int x = lo; x <= hi; x++) v.push_back({power(x), x});
        sort(v.begin(), v.end());
        return v[k - 1].second;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().getKth(12, 15, 2) == 13;
    ok &= Solution().getKth(7, 11, 4) == 7;
    ok &= Solution().getKth(1, 1, 1) == 1;
    cout << (ok ? "OK 1387" : "FAIL 1387") << "\n";
}
