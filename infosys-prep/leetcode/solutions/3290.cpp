// LC 3290 Maximum Multiplication Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxScore(vector<int>& a, vector<int>& b) {
        const long long NEG = LLONG_MIN / 4;
        // best[j] = max score after matching a[0..j] to increasing indices of the prefix of b seen so far
        array<long long, 4> best;
        best.fill(NEG);
        for (int x : b) {
            for (int j = 3; j >= 0; j--) {          // go backwards so x is used for at most one a[j]
                long long prev = (j == 0) ? 0 : best[j - 1];
                if (prev != NEG) best[j] = max(best[j], prev + (long long)a[j] * x);
            }
        }
        return best[3];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{3,2,5,6}, b{2,-6,4,-5,-3,2,-7}; ok &= Solution().maxScore(a, b) == 26; }
    { vector<int> a{-1,4,5,-2}, b{-5,-1,-3,-2,-4}; ok &= Solution().maxScore(a, b) == -1; }
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 4 + rng() % 6; vector<int> a(4), b(n);
        for (auto& v : a) v = (int)(rng() % 201) - 100;
        for (auto& v : b) v = (int)(rng() % 201) - 100;
        long long want = LLONG_MIN;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) for (int l = k + 1; l < n; l++)
            want = max(want, (long long)a[0] * b[i] + (long long)a[1] * b[j] + (long long)a[2] * b[k] + (long long)a[3] * b[l]);
        if (Solution().maxScore(a, b) != want) ok = false;
    }
    cout << (ok ? "OK 3290" : "FAIL 3290") << "\n";
}
