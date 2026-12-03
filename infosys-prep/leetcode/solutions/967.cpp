// LC 967 Numbers With Same Consecutive Differences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> numsSameConsecDiff(int n, int k) {
        // BFS by length: extend every number by a digit last+k or last-k
        vector<int> cur = {1, 2, 3, 4, 5, 6, 7, 8, 9};     // no leading zero
        for (int len = 2; len <= n; len++) {
            vector<int> nxt;
            for (int x : cur) {
                int last = x % 10;
                if (last + k <= 9) nxt.push_back(x * 10 + last + k);
                if (k != 0 && last - k >= 0) nxt.push_back(x * 10 + last - k);   // k = 0: avoid adding twice
            }
            cur = nxt;
        }
        return cur;
    }
};
// ---- tests ----
vector<int> brute(int n, int k) {
    vector<int> r; int lo = 1; for (int i = 1; i < n; i++) lo *= 10;
    for (int x = lo; x < lo * 10; x++) { string s = to_string(x); bool g = true;
        for (size_t i = 1; i < s.size(); i++) if (abs(s[i] - s[i-1]) != k) g = false;
        if (g) r.push_back(x); }
    return r;
}
int main() {
    bool ok = true;
    auto check = [&](int n, int k, vector<int> exp, const char* name) {
        auto r = Solution().numsSameConsecDiff(n, k); sort(r.begin(), r.end()); sort(exp.begin(), exp.end());
        if (r != exp) { ok = false; cout << name << " failed n=" << n << " k=" << k << "\n"; }
    };
    check(3, 7, {181,292,707,818,929}, "ex1");
    check(2, 1, {10,12,21,23,32,34,43,45,54,56,65,67,76,78,87,89,98}, "ex2");
    for (int n = 2; n <= 6 && ok; n++) for (int k = 0; k <= 9; k++) check(n, k, brute(n, k), "brute");
    cout << (ok ? "OK 967" : "FAIL 967") << "\n";
}
