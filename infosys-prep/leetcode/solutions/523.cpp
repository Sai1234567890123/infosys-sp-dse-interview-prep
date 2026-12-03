// LC 523 Continuous Subarray Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        // sum(i+1..j) is a multiple of k  <=>  prefix[j] % k == prefix[i] % k
        unordered_map<int, int> first;     // remainder -> earliest prefix index
        first[0] = -1;                     // empty prefix
        long long pre = 0;
        for (int j = 0; j < (int)nums.size(); j++) {
            pre = (pre + nums[j]) % k;
            auto it = first.find((int)pre);
            if (it == first.end()) first[(int)pre] = j;     // keep only the earliest index
            else if (j - it->second >= 2) return true;      // subarray length must be >= 2
        }
        return false;
    }
};
// ---- tests ----
bool brute(const vector<int>& a, int k) {
    int n = a.size();
    for (int i = 0; i < n; i++) { long long s = a[i]; for (int j = i + 1; j < n; j++) { s += a[j]; if (s % k == 0) return true; } }
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, bool want, const char* tag) {
        bool r = Solution().checkSubarraySum(a, k);
        if (r != want) { ok = false; cout << "FAIL 523 " << tag << "\n"; }
    };
    chk({23,2,4,6,7}, 6, true, "ex1");
    chk({23,2,6,4,7}, 6, true, "ex2");
    chk({23,2,6,4,7}, 13, false, "ex3");
    chk({0}, 1, false, "single zero");
    chk({5,0,0}, 3, true, "two zeros");
    mt19937 rng(23);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 10, k = 1 + rng() % 12;
        vector<int> a(n); for (auto& x : a) x = rng() % 10;
        chk(a, k, brute(a, k), "brute");
    }
    cout << (ok ? "OK 523" : "FAIL 523") << "\n";
}
