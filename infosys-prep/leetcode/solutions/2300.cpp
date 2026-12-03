// LC 2300 Successful Pairs of Spells and Potions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> successfulPairs(vector<int>& spells, vector<int>& potions, long long success) {
        sort(potions.begin(), potions.end());
        int m = potions.size();
        vector<int> res;
        for (int s : spells) {
            long long need = (success + s - 1) / s;   // smallest potion with s * p >= success
            int pos = lower_bound(potions.begin(), potions.end(), need) - potions.begin();
            res.push_back(m - pos);                   // all potions from pos onward work
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { Solution s; vector<int> a = {5,1,3}, b = {1,2,3,4,5}; if (s.successfulPairs(a, b, 7) != vector<int>{4,0,3}) { ok = false; cout << "FAIL 2300 ex1\n"; } }
    { Solution s; vector<int> a = {3,1,2}, b = {8,5,8}; if (s.successfulPairs(a, b, 16) != vector<int>{2,0,2}) { ok = false; cout << "FAIL 2300 ex2\n"; } }
    mt19937 rng(2300);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 8 + 1, m = rng() % 8 + 1; vector<int> a(n), b(m);
        bool big = it % 2;
        for (int& x : a) x = big ? rng() % 100000 + 1 : rng() % 10 + 1;
        for (int& x : b) x = big ? rng() % 100000 + 1 : rng() % 10 + 1;
        long long sc = big ? (long long)(rng() % 10000000000ULL) + 1 : rng() % 60 + 1;
        vector<int> e; for (int x : a) { int c = 0; for (int y : b) c += (long long)x * y >= sc; e.push_back(c); }
        Solution s; if (s.successfulPairs(a, b, sc) != e) { ok = false; cout << "FAIL 2300 brute\n"; }
    }
    if (ok) cout << "OK 2300\n";
}
