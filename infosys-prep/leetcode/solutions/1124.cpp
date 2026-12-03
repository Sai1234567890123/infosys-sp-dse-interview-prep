// LC 1124 Longest Well-Performing Interval
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestWPI(vector<int>& hours) {
        int n = hours.size(), pre = 0, best = 0;
        // score +1 for a tiring day, -1 otherwise; we want the longest subarray with positive sum
        unordered_map<int, int> first;                  // prefix value -> first index where it appeared
        for (int j = 0; j < n; j++) {
            pre += hours[j] > 8 ? 1 : -1;
            if (pre > 0) best = j + 1;                  // whole prefix 0..j is good
            else {
                // need an earlier prefix < pre; since prefixes move by +-1 from 0,
                // the earliest such prefix is the first occurrence of pre - 1
                auto it = first.find(pre - 1);
                if (it != first.end()) best = max(best, j - it->second);
            }
            if (!first.count(pre)) first[pre] = j;
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& h) {
    int n = h.size(), best = 0;
    for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += h[j] > 8 ? 1 : -1; if (s > 0) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> h, int exp, const char* name) {
        int r = Solution().longestWPI(h); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({9,9,6,0,6,6,9}, 3, "ex1");
    check({6,6,6}, 0, "ex2");
    mt19937 rng(1124);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> h(n); for (auto& x : h) x = rng() % 17;
        check(h, brute(h), "brute");
    }
    cout << (ok ? "OK 1124" : "FAIL 1124") << "\n";
}
