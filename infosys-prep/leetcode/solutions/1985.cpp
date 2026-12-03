// LC 1985 Find the Kth Largest Integer in the Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string kthLargestNumber(vector<string>& nums, int k) {
        // no leading zeros: longer string = bigger number, equal length -> compare as text
        auto bigger = [](const string &a, const string &b) {
            if (a.size() != b.size()) return a.size() > b.size();
            return a > b;
        };
        nth_element(nums.begin(), nums.begin() + (k - 1), nums.end(), bigger);
        return nums[k - 1];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> a{"3","6","7","10"}; ok &= Solution().kthLargestNumber(a, 4) == "3"; }
    { vector<string> a{"2","21","12","1"}; ok &= Solution().kthLargestNumber(a, 3) == "2"; }
    { vector<string> a{"0","0"}; ok &= Solution().kthLargestNumber(a, 2) == "0"; }
    mt19937 rng(1985);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10, k = 1 + rng() % n; vector<string> a; vector<long long> v;
        for (int i = 0; i < n; i++) { long long x = rng() % 100000; v.push_back(x); a.push_back(to_string(x)); }
        sort(v.rbegin(), v.rend());
        if (Solution().kthLargestNumber(a, k) != to_string(v[k - 1])) ok = false;
    }
    cout << (ok ? "OK 1985" : "FAIL 1985") << endl;
}
