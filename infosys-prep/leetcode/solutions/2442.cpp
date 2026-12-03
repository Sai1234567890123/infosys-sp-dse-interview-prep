// LC 2442 Count Number of Distinct Integers After Reverse Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int rev(int x) { int r = 0; while (x) { r = r * 10 + x % 10; x /= 10; } return r; }   // 10 -> 1 (leading zero dropped)
public:
    int countDistinctIntegers(vector<int>& nums) {
        unordered_set<int> s;
        for (int x : nums) { s.insert(x); s.insert(rev(x)); }   // originals and their reverses
        return s.size();
    }
};
// ---- tests ----
int brute(vector<int> a) {
    vector<int> all = a;
    for (int x : a) { string t = to_string(x); reverse(t.begin(), t.end()); all.push_back(stoi(t)); }
    sort(all.begin(), all.end());
    return unique(all.begin(), all.end()) - all.begin();
}
int main() {
    bool ok = true;
    { vector<int> a{1,13,10,12,31}; ok &= Solution().countDistinctIntegers(a) == 6; }
    { vector<int> a{2,2,2}; ok &= Solution().countDistinctIntegers(a) == 1; }
    mt19937 rng(2442);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % ((it % 2) ? 1000000 : 150);
        if (Solution().countDistinctIntegers(a) != brute(a)) { ok = false; cout << "FAIL 2442 brute\n"; }
    }
    cout << (ok ? "OK 2442" : "FAIL 2442") << "\n";
}
