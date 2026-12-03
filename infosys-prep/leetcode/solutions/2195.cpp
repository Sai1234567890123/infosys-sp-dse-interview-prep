// LC 2195 Append K Integers With Minimal Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimalKSum(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        long long sum = 0, prev = 0, need = k;    // prev = last number already "used"
        for (int x : nums) {
            if (need == 0) break;
            if (x <= prev) continue;              // duplicate or already passed
            long long take = min(need, x - prev - 1);   // free numbers prev+1 .. x-1
            sum += (prev + 1 + prev + take) * take / 2;  // arithmetic series
            need -= take;
            prev = x;
        }
        sum += (prev + 1 + prev + need) * need / 2;      // remaining numbers after the largest
        return sum;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    set<int> s(a.begin(), a.end()); long long sum = 0;
    for (int x = 1; k > 0; x++) if (!s.count(x)) { sum += x; k--; }
    return sum;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,25,10,25}; ok &= Solution().minimalKSum(a, 2) == 5; }
    { vector<int> a{5,6}; ok &= Solution().minimalKSum(a, 6) == 25; }
    mt19937 rng(67);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        int k = 1 + rng() % 15; vector<int> b = a;
        if (Solution().minimalKSum(b, k) != brute(a, k)) ok = false;
    }
    { vector<int> a{1000000000}; ok &= Solution().minimalKSum(a, 100000000) == 100000000LL * 100000001 / 2; }
    cout << (ok ? "OK 2195" : "FAIL 2195") << "\n";
}
