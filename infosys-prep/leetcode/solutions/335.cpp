// LC 335 Self Crossing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isSelfCrossing(vector<int>& distance) {
        const vector<int>& d = distance;              // short name
        int n = d.size();
        // The newest segment i can only hit segment i-3, i-4 or i-5; check the three shapes.
        for (int i = 3; i < n; i++) {
            // 1) crosses the segment 3 back (spiral closes in)
            if (d[i] >= d[i - 2] && d[i - 1] <= d[i - 3]) return true;
            // 2) touches the segment 4 back head-on (they lie on one line and meet)
            if (i >= 4 && d[i - 1] == d[i - 3] && d[i] + d[i - 4] >= d[i - 2]) return true;
            // 3) crosses the segment 5 back (spiral was growing, then turns in)
            if (i >= 5 && d[i - 2] >= d[i - 4] && d[i - 1] <= d[i - 3] &&
                d[i - 1] + d[i - 5] >= d[i - 3] && d[i] + d[i - 4] >= d[i - 2]) return true;
        }
        return false;
    }
};
// ---- tests ----
bool brute(vector<int>& d) {
    int dx[] = {0, -1, 0, 1}, dy[] = {1, 0, -1, 0};
    vector<array<long long,4>> seg;                   // minx, maxx, miny, maxy
    long long x = 0, y = 0;
    for (size_t i = 0; i < d.size(); i++) {
        long long nx = x + dx[i % 4] * d[i], ny = y + dy[i % 4] * d[i];
        array<long long,4> s = {min(x, nx), max(x, nx), min(y, ny), max(y, ny)};
        for (size_t j = 0; j + 1 < i; j++) {          // all non-adjacent earlier segments
            auto& t = seg[j];
            if (max(s[0], t[0]) <= min(s[1], t[1]) && max(s[2], t[2]) <= min(s[3], t[3])) return true;
        }
        seg.push_back(s); x = nx; y = ny;
    }
    return false;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> d, bool exp) {
        bool got = Solution().isSelfCrossing(d);
        if (got != exp) { good = false; printf("FAIL 335 got %d exp %d\n", got, exp); }
    };
    check({2,1,1,2}, true);
    check({1,2,3,4}, false);
    check({1,1,1,2,1}, true);
    mt19937 rng(48);
    for (int t = 0; t < 2000 && good; t++) {
        int n = 1 + rng() % 9; vector<int> d(n);
        int mode = rng() % 3;
        for (int i = 0; i < n; i++) d[i] = mode == 0 ? 1 + rng() % 4 : (mode == 1 ? i + 1 + rng() % 3 : 1 + rng() % 8);
        check(d, brute(d));
    }
    if (good) puts("OK 335");
}
