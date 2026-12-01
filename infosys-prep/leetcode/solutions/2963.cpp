// LC 2963 Count the Number of Good Partitions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfGoodPartitions(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        unordered_map<int, int> last;                 // last index of each value
        int n = nums.size();
        for (int i = 0; i < n; i++) last[nums[i]] = i;
        long long ans = 1;
        int reach = 0;                                // furthest last-occurrence seen in current block
        for (int i = 0; i < n - 1; i++) {
            reach = max(reach, last[nums[i]]);
            if (reach == i) ans = ans * 2 % MOD;      // a cut after i is allowed: cut or not
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), cnt = 0;
    for (int m = 0; m < (1 << (n - 1)); m++) {        // bit i: cut after i
        vector<int> blk(n); int b = 0;
        for (int i = 0; i < n; i++) { blk[i] = b; if (i < n - 1 && (m >> i & 1)) b++; }
        bool good = true;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (a[i] == a[j] && blk[i] != blk[j]) good = false;
        cnt += good;
    }
    return cnt;
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {1,2,3,4}, b = {1,1,1,1}, c = {1,2,1,3};
    ok &= s.numberOfGoodPartitions(a) == 8; ok &= s.numberOfGoodPartitions(b) == 1; ok &= s.numberOfGoodPartitions(c) == 2;
    mt19937 rng(5);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 6 + 1;
        if (s.numberOfGoodPartitions(v) != brute(v)) ok = false;
    }
    cout << (ok ? "OK 2963" : "FAIL 2963") << endl;
}
