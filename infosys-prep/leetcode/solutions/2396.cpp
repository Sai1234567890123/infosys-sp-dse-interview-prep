// LC 2396 Strictly Palindromic Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isStrictlyPalindromic(int n) {
        // For n >= 5, in base n-2 we get n = 1*(n-2) + 2 -> digits "12", not a palindrome.
        // For n = 4 the only base is 2: 4 = "100", not a palindrome. So the answer is always false.
        (void)n;
        return false;
    }
};
// ---- tests ----
bool brute(int n) {
    for (int b = 2; b <= n - 2; b++) {
        vector<int> d; for (int x = n; x; x /= b) d.push_back(x % b);
        if (d != vector<int>(d.rbegin(), d.rend())) return false;
    }
    return true;
}
int main() {
    bool ok = true;
    if (Solution().isStrictlyPalindromic(9) != false) { ok = false; cout << "ex1 failed\n"; }
    if (Solution().isStrictlyPalindromic(4) != false) { ok = false; cout << "ex2 failed\n"; }
    for (int n = 4; n <= 3000 && ok; n++) if (Solution().isStrictlyPalindromic(n) != brute(n)) { ok = false; cout << "brute failed " << n << "\n"; }
    cout << (ok ? "OK 2396" : "FAIL 2396") << "\n";
}
