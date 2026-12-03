// LC 1641 Count Sorted Vowel Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countVowelStrings(int n) {
        // dp[v] = number of sorted strings of current length ending in vowel v (or any vowel <= v)
        vector<int> dp(5, 1);                 // length 1: one string per vowel
        for (int len = 2; len <= n; len++)
            for (int v = 1; v < 5; v++) dp[v] += dp[v - 1]; // prefix sum: may follow any vowel <= v
        return accumulate(dp.begin(), dp.end(), 0);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().countVowelStrings(1) != 5) { ok = false; cout << "FAIL 1641 ex1\n"; }
    if (Solution().countVowelStrings(2) != 15) { ok = false; cout << "FAIL 1641 ex2\n"; }
    if (Solution().countVowelStrings(33) != 66045) { ok = false; cout << "FAIL 1641 ex3\n"; }
    for (int n = 1; n <= 50; n++) {       // brute: closed form C(n+4, 4)
        long long c = 1LL * (n + 4) * (n + 3) * (n + 2) * (n + 1) / 24;
        if (Solution().countVowelStrings(n) != c) { ok = false; cout << "FAIL 1641 formula " << n << "\n"; }
    }
    if (ok) cout << "OK 1641\n";
}
