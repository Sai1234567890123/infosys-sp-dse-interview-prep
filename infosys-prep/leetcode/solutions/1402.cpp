// LC 1402 Reducing Dishes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSatisfaction(vector<int>& satisfaction) {
        sort(satisfaction.rbegin(), satisfaction.rend());   // best dishes first
        int suffix = 0;   // sum of dishes chosen so far
        int total = 0;    // like-time coefficient of the chosen set
        for (int s : satisfaction) {
            // adding s in front shifts every chosen dish one slot later: total gains suffix + s
            if (suffix + s <= 0) break;
            suffix += s;
            total += suffix;
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(a[i]);
        sort(s.begin(), s.end()); int t = 0; for (size_t i = 0; i < s.size(); i++) t += (int)(i + 1) * s[i]; best = max(best, t);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{-1,-8,0,5,-9}; ok &= Solution().maxSatisfaction(a) == 14; }
    { vector<int> a{4,3,2}; ok &= Solution().maxSatisfaction(a) == 20; }
    { vector<int> a{-1,-4,-5}; ok &= Solution().maxSatisfaction(a) == 0; }
    mt19937 rng(1402);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 21) - 10;
        int exp = brute(a); if (Solution().maxSatisfaction(a) != exp) ok = false;
    }
    cout << (ok ? "OK 1402" : "FAIL 1402") << "\n";
}
