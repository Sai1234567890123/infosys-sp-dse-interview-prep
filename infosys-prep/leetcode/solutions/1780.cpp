// LC 1780 Check if Number is a Sum of Powers of Three
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkPowersOfThree(int n) {
        // distinct powers of 3 <=> every base-3 digit is 0 or 1
        while (n > 0) {
            if (n % 3 == 2) return false;   // a digit 2 would need the same power twice
            n /= 3;
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().checkPowersOfThree(12) == true;
    ok &= Solution().checkPowersOfThree(91) == true;
    ok &= Solution().checkPowersOfThree(21) == false;
    // brute: all sums of subsets of {1,3,9,...,3^8}
    vector<int> p{1}; while (p.size() < 9) p.push_back(p.back() * 3);
    set<int> sums;
    for (int mask = 0; mask < (1 << 9); mask++) { int s = 0; for (int i = 0; i < 9; i++) if (mask >> i & 1) s += p[i]; sums.insert(s); }
    for (int n = 1; n <= 9841 && ok; n++) if (Solution().checkPowersOfThree(n) != (bool)sums.count(n)) ok = false;   // 9841 = 1+3+...+3^8
    cout << (ok ? "OK 1780" : "FAIL 1780") << "\n";
}
