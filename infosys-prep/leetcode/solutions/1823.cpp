// LC 1823 Find the Winner of the Circular Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findTheWinner(int n, int k) {
        // Josephus: J(1) = 0, J(i) = (J(i-1) + k) % i   (0-indexed survivor among i people)
        int pos = 0;
        for (int i = 2; i <= n; i++) pos = (pos + k) % i;   // re-label after each removal
        return pos + 1;                                     // friends are numbered from 1
    }
};
// ---- tests ----
int brute(int n, int k) {
    vector<int> a(n); iota(a.begin(), a.end(), 1); int i = 0;
    while (a.size() > 1) { i = (i + k - 1) % a.size(); a.erase(a.begin() + i); }
    return a[0];
}
int main() {
    bool ok = true;
    ok &= Solution().findTheWinner(5, 2) == 3;
    ok &= Solution().findTheWinner(6, 5) == 1;
    for (int n = 1; n <= 60 && ok; n++) for (int k = 1; k <= n; k++)
        if (Solution().findTheWinner(n, k) != brute(n, k)) { ok = false; cout << "FAIL 1823 brute\n"; }
    cout << (ok ? "OK 1823" : "FAIL 1823") << "\n";
}
