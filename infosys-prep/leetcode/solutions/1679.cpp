// LC 1679 Max Number of K-Sum Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxOperations(vector<int>& nums, int k) {
        unordered_map<int, int> waiting;   // values seen so far that are still unpaired
        int ops = 0;
        for (int x : nums) {
            auto it = waiting.find(k - x);
            if (it != waiting.end() && it->second > 0) {   // pair x with an earlier k - x
                it->second--;
                ops++;
            } else {
                waiting[x]++;
            }
        }
        return ops;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k, vector<bool>& used, int i) {   // try every pairing
    int n = a.size(); while (i < n && used[i]) i++;
    if (i >= n) return 0;
    used[i] = true; int best = brute(a, k, used, i + 1);   // leave a[i] unpaired
    for (int j = i + 1; j < n; j++) if (!used[j] && a[i] + a[j] == k) { used[j] = true; best = max(best, 1 + brute(a, k, used, i + 1)); used[j] = false; }
    used[i] = false; return best;
}
int main() {
    bool ok = true;
    { Solution s; vector<int> a = {1,2,3,4}; if (s.maxOperations(a, 5) != 2) { ok = false; cout << "FAIL 1679 ex1\n"; } }
    { Solution s; vector<int> a = {3,1,3,4,3}; if (s.maxOperations(a, 6) != 1) { ok = false; cout << "FAIL 1679 ex2\n"; } }
    mt19937 rng(1679);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1, k = rng() % 8 + 2; vector<int> a(n); for (int& x : a) x = rng() % 7 + 1;
        vector<bool> u(n); Solution s;
        if (s.maxOperations(a, k) != brute(a, k, u, 0)) { ok = false; cout << "FAIL 1679 brute\n"; }
    }
    if (ok) cout << "OK 1679\n";
}
