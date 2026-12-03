// LC 2126 Destroying Asteroids
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool asteroidsDestroyed(int mass, vector<int>& asteroids) {
        sort(asteroids.begin(), asteroids.end());    // eat the smallest first: mass only grows
        long long m = mass;                          // total can reach 10^10, use long long
        for (int a : asteroids) {
            if (m < a) return false;                 // smallest remaining is too big: nothing else fits either
            m += a;
        }
        return true;
    }
};
// ---- tests ----
bool brute(int mass, vector<int> a) {
    sort(a.begin(), a.end());
    do { long long m = mass; bool ok = true; for (int x : a) { if (m < x) { ok = false; break; } m += x; } if (ok) return true; }
    while (next_permutation(a.begin(), a.end()));
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{3,9,19,5,21}; ok &= Solution().asteroidsDestroyed(10, a) == true; }
    { vector<int> a{4,9,23,4}; ok &= Solution().asteroidsDestroyed(5, a) == false; }
    mt19937 rng(151);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6, mass = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 30;
        if (Solution().asteroidsDestroyed(mass, a) != brute(mass, a)) ok = false;
    }
    cout << (ok ? "OK 2126" : "FAIL 2126") << "\n";
}
