// LC 670 Maximum Swap
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumSwap(int num) {
        string s = to_string(num);
        int last[10];
        fill(last, last + 10, -1);
        for (int i = 0; i < (int)s.size(); i++) last[s[i] - '0'] = i;   // last position of each digit
        for (int i = 0; i < (int)s.size(); i++)
            for (int d = 9; d > s[i] - '0'; d--)            // biggest digit that appears later
                if (last[d] > i) { swap(s[i], s[last[d]]); return stoi(s); }
        return num;   // digits already non-increasing
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) { int r = Solution().maximumSwap(n); if (r != exp) { ok = false; printf("FAIL 670 %d got %d exp %d\n", n, r, exp); } };
    chk(2736, 7236); chk(9973, 9973); chk(0, 0);
    mt19937 rng(26);
    for (int t = 0; t < 500; t++) {   // brute: try every swap
        int n = (t < 200) ? t : rng() % 100000001; string s = to_string(n); int best = n;
        for (size_t a = 0; a < s.size(); a++) for (size_t b = a + 1; b < s.size(); b++) { string u = s; swap(u[a], u[b]); best = max(best, stoi(u)); }
        chk(n, best);
    }
    if (ok) puts("OK 670");
}
