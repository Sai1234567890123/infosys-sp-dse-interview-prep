// LC 2121 Intervals Between Identical Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> getDistances(vector<int>& arr) {
        int n = arr.size();
        vector<long long> ans(n, 0);
        unordered_map<int, pair<long long, long long>> L;   // value -> {count, sum of indices} seen so far
        for (int i = 0; i < n; i++) {                       // distances to equal elements on the left
            auto& [c, s] = L[arr[i]];
            ans[i] += c * i - s;
            c++; s += i;
        }
        unordered_map<int, pair<long long, long long>> R;
        for (int i = n - 1; i >= 0; i--) {                  // distances to equal elements on the right
            auto& [c, s] = R[arr[i]];
            ans[i] += s - c * i;
            c++; s += i;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,1,3,1,2,3,3}; ok &= Solution().getDistances(a) == vector<long long>{4,2,7,2,4,4,5}; }
    { vector<int> a{10,5,10,10}; ok &= Solution().getDistances(a) == vector<long long>{5,0,3,4}; }
    mt19937 rng(30);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3;
        vector<long long> e(n, 0); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (a[i] == a[j]) e[i] += abs(i - j); ok &= Solution().getDistances(a) == e; }
    puts(ok ? "OK 2121" : "FAIL 2121");
}
