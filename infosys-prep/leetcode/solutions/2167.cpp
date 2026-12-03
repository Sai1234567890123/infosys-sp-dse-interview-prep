// LC 2167 Minimum Time to Remove All Cars Containing Illegal Goods
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTime(string s) {
        int n = s.size();
        int left = 0;                                // best cost to clean s[0..i] (left pops + middle removals)
        int ans = n;                                 // pop every car from the right
        for (int i = 0; i < n; i++) {
            // either pop all of s[0..i] from the left (i+1), or keep the best so far and remove s[i] for 2 if illegal
            left = min(left + (s[i] == '1' ? 2 : 0), i + 1);
            ans = min(ans, left + (n - 1 - i));      // everything after i is popped from the right
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s) {                        // try every left-pop count a and right-pop count b
    int n = s.size(), best = INT_MAX;
    for (int a = 0; a <= n; a++) for (int b = 0; a + b <= n; b++) {
        int c = a + b; for (int i = a; i < n - b; i++) if (s[i] == '1') c += 2;
        best = min(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumTime("1100101") == 5;
    ok &= Solution().minimumTime("0010") == 2;
    if (!ok) { cout << "FAIL 2167 examples\n"; return 0; }
    mt19937 rng(89);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 14; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        if (Solution().minimumTime(s) != brute(s)) { cout << "FAIL 2167 brute\n"; return 0; }
    }
    cout << "OK 2167\n";
}
