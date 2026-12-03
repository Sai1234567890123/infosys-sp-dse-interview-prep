// LC 2222 Number of Ways to Select Buildings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfWays(string s) {
        long long total0 = count(s.begin(), s.end(), '0'), total1 = s.size() - total0;
        long long left0 = 0, left1 = 0, ans = 0;
        for (char c : s) {
            // fix the middle building: "010" needs a 0 on each side, "101" a 1 on each side
            if (c == '1') ans += left0 * (total0 - left0);
            else          ans += left1 * (total1 - left1);
            if (c == '0') left0++; else left1++;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().numberOfWays("001101") == 6;
    ok &= Solution().numberOfWays("11100") == 0;
    if (!ok) { cout << "FAIL 2222 examples\n"; return 0; }
    mt19937 rng(97);
    for (int it = 0; it < 400; it++) {
        int n = 3 + rng() % 15; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        long long b = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) if (s[i] != s[j] && s[j] != s[k]) b++;
        if (Solution().numberOfWays(s) != b) { cout << "FAIL 2222 brute\n"; return 0; }
    }
    cout << "OK 2222\n";
}
