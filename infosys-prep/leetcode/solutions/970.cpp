// LC 970 Powerful Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> powerfulIntegers(int x, int y, int bound) {
        set<int> found;
        for (long long a = 1; a <= bound; a *= x) {          // x^i, at most ~20 values
            for (long long b = 1; a + b <= bound; b *= y) {  // y^j
                found.insert(a + b);
                if (y == 1) break;                           // 1^j never changes
            }
            if (x == 1) break;
        }
        return vector<int>(found.begin(), found.end());
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.powerfulIntegers(2, 3, 10) == vector<int>({2,3,4,5,7,9,10});
    ok &= sol.powerfulIntegers(3, 5, 15) == vector<int>({2,4,6,8,10,14});
    for (int t = 0; t < 300 && ok; t++) {
        int x = t % 6 + 1, y = (t / 6) % 6 + 1, bound = (t * 37) % 200;
        set<int> s;
        for (int v = 0; v <= bound; v++) {
            for (long long a = 1; a <= v; a *= x) { for (long long b = 1; a + b <= v; b *= y) { if (a + b == v) s.insert(v); if (y == 1) break; } if (x == 1) break; }
        }
        if (sol.powerfulIntegers(x, y, bound) != vector<int>(s.begin(), s.end())) ok = false;
    }
    ok &= sol.powerfulIntegers(1, 1, 0).empty();
    puts(ok ? "OK 970" : "FAIL 970");
}
