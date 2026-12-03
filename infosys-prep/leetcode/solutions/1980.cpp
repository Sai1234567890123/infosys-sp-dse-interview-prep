// LC 1980 Find Unique Binary String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string findDifferentBinaryString(vector<string>& nums) {
        // Cantor's diagonal: make bit i differ from bit i of nums[i].
        // Then the answer differs from every nums[i] at position i, so it is none of them.
        int n = nums.size();
        string ans(n, '0');
        for (int i = 0; i < n; i++) ans[i] = nums[i][i] == '0' ? '1' : '0';
        return ans;
    }
};
// ---- tests ----
bool valid(vector<string>& nums, const string& r) {
    if (r.size() != nums.size()) return false;
    for (char c : r) if (c != '0' && c != '1') return false;
    return find(nums.begin(), nums.end(), r) == nums.end();
}
int main() {
    bool ok = true;
    vector<vector<string>> ex = {{"01","10"}, {"00","01"}, {"111","011","001"}};
    for (auto& v : ex) if (!valid(v, Solution().findDifferentBinaryString(v))) { ok = false; cout << "example failed\n"; }
    mt19937 rng(1980);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> all(1 << n); iota(all.begin(), all.end(), 0); shuffle(all.begin(), all.end(), rng);
        vector<string> v; for (int i = 0; i < n; i++) { string s; for (int b = n - 1; b >= 0; b--) s += char('0' + (all[i] >> b & 1)); v.push_back(s); }
        if (!valid(v, Solution().findDifferentBinaryString(v))) { ok = false; cout << "random failed\n"; }
    }
    cout << (ok ? "OK 1980" : "FAIL 1980") << "\n";
}
