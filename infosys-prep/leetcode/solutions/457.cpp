// LC 457 Circular Array Loop
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool circularArrayLoop(vector<int>& nums) {
        int n = nums.size();
        auto nxt = [&](int i) { return ((i + nums[i]) % n + n) % n; };
        // color: 0 = unvisited, 1 = on the current walk, 2 = finished (known: no valid cycle through it)
        vector<int> color(n, 0);
        for (int s = 0; s < n; s++) {
            if (color[s]) continue;
            bool fwd = nums[s] > 0;
            int i = s;
            vector<int> path;
            while (true) {
                if ((nums[i] > 0) != fwd) break;          // direction changed: walk is invalid
                if (color[i] == 2) break;                 // reaches an already-checked node
                if (color[i] == 1) {                      // came back to this walk: a cycle
                    if (nxt(i) != i) return true;         // length > 1
                    break;                                // self-loop does not count
                }
                color[i] = 1; path.push_back(i);
                i = nxt(i);
            }
            for (int v : path) color[v] = 2;              // every node is processed once overall
        }
        return false;
    }
};
// ---- tests ----
bool brute(vector<int> a) {   // from each start walk n steps then check the cycle it lands in
    int n = a.size(); auto nx = [&](int i) { return ((i + a[i]) % n + n) % n; };
    for (int s = 0; s < n; s++) {
        int i = s; for (int t = 0; t < n; t++) i = nx(i);   // now i is on a cycle
        int j = i; bool same = true, len1 = nx(i) == i;
        do { if ((a[j] > 0) != (a[i] > 0)) same = false; j = nx(j); } while (j != i);
        if (same && !len1) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, bool exp) { bool r = Solution().circularArrayLoop(a); if (r != exp) { ok = false; printf("FAIL 457 n=%zu got %d exp %d\n", a.size(), r, exp); } };
    chk({2,-1,1,2,2}, true); chk({-1,-2,-3,-4,-5,6}, false); chk({1,-1,5,1,4}, true);
    mt19937 rng(5);
    for (int t = 0; t < 500; t++) { int n = rng() % 7 + 1; vector<int> a(n); for (auto& v : a) { v = (int)(rng() % 9) - 4; if (!v) v = 1; } chk(a, brute(a)); }
    if (ok) puts("OK 457");
}
