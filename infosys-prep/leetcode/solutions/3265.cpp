// LC 3265 Count Almost Equal Pairs I
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // pad both numbers to the same length (leading zeros are allowed after a swap)
    static bool almostEqual(int x, int y) {
        string a = to_string(x), b = to_string(y);
        while (a.size() < b.size()) a = "0" + a;
        while (b.size() < a.size()) b = "0" + b;
        vector<int> diff;
        for (int i = 0; i < (int)a.size(); i++) if (a[i] != b[i]) diff.push_back(i);
        if (diff.empty()) return true;               // already equal
        // one swap fixes exactly two mismatched positions holding crossed digits
        return diff.size() == 2 && a[diff[0]] == b[diff[1]] && a[diff[1]] == b[diff[0]];
    }
public:
    int countPairs(vector<int>& nums) {
        int n = nums.size(), cnt = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (almostEqual(nums[i], nums[j])) cnt++;
        return cnt;
    }
};
// ---- tests ----
set<int> reach(int x) {   // all values from at most one swap of x's digits
    string s = to_string(x); set<int> r{x};
    for (size_t i = 0; i < s.size(); i++) for (size_t j = i + 1; j < s.size(); j++) { string t = s; swap(t[i], t[j]); r.insert(stoi(t)); }
    return r;
}
int brute(vector<int> a) {
    int c = 0;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++)
        if (reach(a[i]).count(a[j]) || reach(a[j]).count(a[i])) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{3,12,30,17,21}; ok &= Solution().countPairs(a) == 2; }
    { vector<int> a{1,1,1,1,1}; ok &= Solution().countPairs(a) == 10; }
    { vector<int> a{123,231}; ok &= Solution().countPairs(a) == 0; }
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8; vector<int> a(n); for (auto& x : a) x = 1 + rng() % (rng() % 2 ? 120 : 1000);
        if (Solution().countPairs(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3265" : "FAIL 3265") << "\n";
}
