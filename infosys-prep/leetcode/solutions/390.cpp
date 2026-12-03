// LC 390 Elimination Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lastRemaining(int n) {
        // The remaining numbers always form an arithmetic sequence head, head+step, ...
        // Track only its first element, the step and how many are left.
        long long head = 1, step = 1, remaining = n;
        bool leftToRight = true;
        while (remaining > 1) {
            // the head is removed when going left to right, or right to left with an odd count
            if (leftToRight || remaining % 2 == 1) head += step;
            remaining /= 2;              // every second number is removed
            step *= 2;                   // gaps double
            leftToRight = !leftToRight;
        }
        return (int)head;
    }
};
// ---- tests ----
int brute(int n) {
    vector<int> a(n); iota(a.begin(), a.end(), 1); bool ltr = true;
    while (a.size() > 1) {
        vector<int> b;
        if (ltr) { for (size_t i = 1; i < a.size(); i += 2) b.push_back(a[i]); }
        else { int sz = a.size(); for (int i = sz - 2; i >= 0; i -= 2) b.push_back(a[i]); reverse(b.begin(), b.end()); }
        a = b; ltr = !ltr;
    }
    return a[0];
}
int main() {
    bool ok = true;
    if (Solution().lastRemaining(9) != 6) { ok = false; cout << "ex1 failed\n"; }
    if (Solution().lastRemaining(1) != 1) { ok = false; cout << "ex2 failed\n"; }
    for (int n = 1; n <= 3000 && ok; n++) if (Solution().lastRemaining(n) != brute(n)) { ok = false; cout << "brute failed " << n << "\n"; }
    cout << (ok ? "OK 390" : "FAIL 390") << "\n";
}
