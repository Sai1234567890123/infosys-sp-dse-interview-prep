// LC 954 Array of Doubled Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canReorderDoubled(vector<int>& arr) {
        map<int, int> cnt;
        for (int x : arr) cnt[x]++;
        vector<int> keys;
        for (auto& [x, c] : cnt) keys.push_back(x);
        // smallest absolute value first: it cannot be the double of anything left, so it must pair with 2x
        sort(keys.begin(), keys.end(), [](int a, int b) { return abs(a) < abs(b); });
        for (int x : keys) {
            int c = cnt[x];
            if (c == 0) continue;
            if (x == 0) { if (c % 2) return false; continue; }  // zeros pair with each other
            auto it = cnt.find(2 * x);
            if (it == cnt.end() || it->second < c) return false;
            it->second -= c;
        }
        return true;
    }
};
// ---- tests ----
bool brute(vector<int> a) { // try to pair a[0] with any partner
    if (a.empty()) return true;
    for (size_t j = 1; j < a.size(); j++) if (a[j] == 2 * a[0] || a[0] == 2 * a[j]) {
        vector<int> b; for (size_t k = 1; k < a.size(); k++) if (k != j) b.push_back(a[k]);
        if (brute(b)) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,1,3,6},{2,1,2,6},{4,-2,2,-4}}; vector<bool> out = {false,false,true};
    for (int i = 0; i < 3; i++) if (Solution().canReorderDoubled(in[i]) != out[i]) { ok = false; cout << "FAIL 954 ex" << i + 1 << "\n"; }
    mt19937 rng(29);
    for (int it = 0; it < 500 && ok; it++) {
        vector<int> a; int h = rng() % 4 + 1;
        for (int i = 0; i < h; i++) { int x = (int)(rng() % 9) - 4; a.push_back(x); a.push_back(2 * x); }
        if (rng() % 2) a[rng() % a.size()] = (int)(rng() % 17) - 8;
        shuffle(a.begin(), a.end(), rng);
        if (Solution().canReorderDoubled(a) != brute(a)) { ok = false; cout << "FAIL 954 brute\n"; }
    }
    if (ok) cout << "OK 954\n";
}
