// LC 3147 Taking Maximum Energy From the Mystic Dungeon
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumEnergy(vector<int>& energy, int k) {
        int n = energy.size(), best = INT_MIN;
        vector<int> gain(energy);                 // gain[i] = total collected starting at i
        for (int i = n - 1; i >= 0; i--) {
            if (i + k < n) gain[i] += gain[i + k];  // suffix sum along the k-step chain
            best = max(best, gain[i]);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& e, int k) { int b = INT_MIN; for (int s = 0; s < (int)e.size(); s++) { int t = 0; for (int i = s; i < (int)e.size(); i += k) t += e[i]; b = max(b, t); } return b; }
int main() {
    bool ok = true;
    { vector<int> e{5,2,-10,-5,1}; ok &= Solution().maximumEnergy(e,3) == 3; }
    { vector<int> e{-2,-3,-1}; ok &= Solution().maximumEnergy(e,2) == -1; }
    mt19937 rng(5);
    for (int t = 0; t < 300 && ok; t++) { int n = 2 + rng() % 9, k = 1 + rng() % (n - 1); vector<int> e(n); for (auto& x : e) x = (int)(rng() % 21) - 10; ok &= Solution().maximumEnergy(e,k) == brute(e,k); }
    puts(ok ? "OK 3147" : "FAIL 3147");
}
