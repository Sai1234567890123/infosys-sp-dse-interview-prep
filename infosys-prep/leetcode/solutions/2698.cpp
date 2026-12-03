// LC 2698 Find the Punishment Number of an Integer
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // can the digits of x be cut into pieces that sum to target?
    bool canSplit(int x, int target) {
        if (target < 0 || x < target) return false;   // pieces sum to at most x itself
        if (x == target) return true;                 // take the whole remaining number
        // the last piece is x % 10, x % 100, x % 1000, ...
        for (int p = 10; p <= x; p *= 10)
            if (canSplit(x / p, target - x % p)) return true;
        return false;
    }
public:
    int punishmentNumber(int n) {
        int sum = 0;
        for (int i = 1; i <= n; i++)
            if (canSplit(i * i, i)) sum += i * i;
        return sum;
    }
};
// ---- tests ----
bool bruteOk(int i) {   // try every set of cut positions in the decimal string
    string s = to_string(i * i); int L = s.size();
    for (int mask = 0; mask < (1 << (L - 1)); mask++) {
        long long tot = 0, cur = 0;
        for (int k = 0; k < L; k++) { cur = cur * 10 + (s[k] - '0');
            if (k == L - 1 || (mask >> k & 1)) { tot += cur; cur = 0; } }
        if (tot == i) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().punishmentNumber(10) == 182;
    ok &= Solution().punishmentNumber(37) == 1478;
    if (!ok) { cout << "FAIL 2698 examples\n"; return 0; }
    int s = 0;
    for (int n = 1; n <= 1000; n++) {
        if (bruteOk(n)) s += n * n;
        if (n % 37 == 0 || n == 1000) if (Solution().punishmentNumber(n) != s) { cout << "FAIL 2698 brute\n"; return 0; }
    }
    cout << "OK 2698\n";
}
