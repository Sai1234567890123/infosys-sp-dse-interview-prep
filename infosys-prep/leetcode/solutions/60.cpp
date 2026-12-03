// LC 60 Permutation Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string getPermutation(int n, int k) {
        vector<int> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
        string digits;
        for (int i = 1; i <= n; i++) digits += char('0' + i);
        string res;
        k--;                                        // 0-based rank
        for (int i = n; i >= 1; i--) {
            // each choice of the next digit covers (i-1)! permutations
            int idx = k / fact[i - 1];
            res += digits[idx];
            digits.erase(digits.begin() + idx);
            k %= fact[i - 1];
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().getPermutation(3, 3) != "213") { ok = false; cout << "FAIL 60 ex1\n"; }
    if (Solution().getPermutation(4, 9) != "2314") { ok = false; cout << "FAIL 60 ex2\n"; }
    if (Solution().getPermutation(3, 1) != "123") { ok = false; cout << "FAIL 60 ex3\n"; }
    for (int n = 1; n <= 7 && ok; n++) {            // compare with next_permutation order
        string s; for (int i = 1; i <= n; i++) s += char('0' + i);
        int k = 1;
        do { if (Solution().getPermutation(n, k) != s) { ok = false; cout << "FAIL 60 brute\n"; break; } k++; } while (next_permutation(s.begin(), s.end()));
    }
    if (ok) cout << "OK 60\n";
}
