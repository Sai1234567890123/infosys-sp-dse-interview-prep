// LC 2433 Find The Original Array of Prefix Xor
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findArray(vector<int>& pref) {
        vector<int> arr(pref.size());
        arr[0] = pref[0];
        // pref[i] = pref[i-1] ^ arr[i]  =>  arr[i] = pref[i] ^ pref[i-1]
        for (size_t i = 1; i < pref.size(); i++) arr[i] = pref[i] ^ pref[i - 1];
        return arr;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> p{5,2,0,3,1}; if (s.findArray(p) != vector<int>{5,7,2,3,2}) ok = false; }
    { vector<int> p{13}; if (s.findArray(p) != vector<int>{13}) ok = false; }
    mt19937 rng(29);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n), p(n); for (auto &x : a) x = rng() % 1000001;
        p[0] = a[0]; for (int i = 1; i < n; i++) p[i] = p[i - 1] ^ a[i];
        if (s.findArray(p) != a) ok = false;
    }
    puts(ok ? "OK 2433" : "FAIL 2433");
}
