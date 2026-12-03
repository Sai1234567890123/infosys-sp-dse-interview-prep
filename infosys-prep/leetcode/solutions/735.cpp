// LC 735 Asteroid Collision
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> st;  // surviving asteroids so far; used as a stack
        for (int a : asteroids) {
            bool alive = true;
            // only a left-mover meeting a right-mover on top of the stack collides
            while (alive && a < 0 && !st.empty() && st.back() > 0) {
                if (st.back() < -a) st.pop_back();          // top explodes, keep checking
                else if (st.back() == -a) { st.pop_back(); alive = false; }  // both explode
                else alive = false;                          // a explodes
            }
            if (alive) st.push_back(a);
        }
        return st;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a) {
    while (true) {
        bool changed = false;
        for (size_t i = 0; i + 1 < a.size(); i++) if (a[i] > 0 && a[i + 1] < 0) {
            if (a[i] > -a[i + 1]) a.erase(a.begin() + i + 1);
            else if (a[i] < -a[i + 1]) a.erase(a.begin() + i);
            else a.erase(a.begin() + i, a.begin() + i + 2);
            changed = true; break;
        }
        if (!changed) return a;
    }
}
int main() {
    bool ok = true;
    vector<int> a = {5,10,-5}, b = {8,-8}, c = {10,2,-5};
    if (Solution().asteroidCollision(a) != vector<int>{5,10}) { ok = false; cout << "FAIL 735 ex1\n"; }
    if (Solution().asteroidCollision(b) != vector<int>{}) { ok = false; cout << "FAIL 735 ex2\n"; }
    if (Solution().asteroidCollision(c) != vector<int>{10}) { ok = false; cout << "FAIL 735 ex3\n"; }
    mt19937 rng(4);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 2; vector<int> v(n);
        for (auto& x : v) { x = rng() % 5 + 1; if (rng() % 2) x = -x; }
        if (brute(v) != Solution().asteroidCollision(v)) { ok = false; cout << "FAIL 735 brute\n"; }
    }
    if (ok) cout << "OK 735\n";
}
