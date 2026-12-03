// LC 673 Number of Longest Increasing Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> len(n, 1), cnt(n, 1);              // LIS length ending at i, and how many such
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++) if (nums[j] < nums[i]) {
                if (len[j] + 1 > len[i]) { len[i] = len[j] + 1; cnt[i] = cnt[j]; } // new best length
                else if (len[j] + 1 == len[i]) cnt[i] += cnt[j];                   // another way
            }
        int best = *max_element(len.begin(), len.end()), ans = 0;
        for (int i = 0; i < n; i++) if (len[i] == best) ans += cnt[i];
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), bl = 0, bc = 0;
    for (int m = 1; m < (1 << n); m++) {
        int last = INT_MIN, l = 0; bool inc = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (l && a[i] <= last) inc = false; last = a[i]; l++; }
        if (!inc) continue;
        if (l > bl) bl = l, bc = 1; else if (l == bl) bc++;
    }
    return bc;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().findNumberOfLIS(a) != e) ok = false, cout << "FAIL 673 ex\n"; };
    chk({1,3,5,4,7}, 2); chk({2,2,2,2,2}, 5);
    mt19937 rng(28);
    for (int t = 0; t < 300; t++) {
        int n = rng()%10+1; vector<int> a(n); for (auto& x : a) x = rng()%6;
        if (Solution().findNumberOfLIS(a) != brute(a)) { ok = false; cout << "FAIL 673 brute\n"; break; }
    }
    if (ok) cout << "OK 673\n";
}
