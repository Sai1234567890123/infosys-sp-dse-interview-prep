// LC 978 Longest Turbulent Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTurbulenceSize(vector<int>& arr) {
        int n = arr.size(), best = 1;
        int up = 1, down = 1;   // longest turbulent run ending here whose last step went up / down
        for (int i = 1; i < n; i++) {
            if (arr[i] > arr[i - 1])      { up = down + 1; down = 1; }  // an up step extends a run that ended going down
            else if (arr[i] < arr[i - 1]) { down = up + 1; up = 1; }
            else                          { up = down = 1; }            // equal values break every run
            best = max(best, max(up, down));
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 1;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        bool good = true;
        for (int k = i; k < j && good; k++) {
            if (a[k] == a[k + 1]) good = false;
            if (k > i && ((a[k] > a[k - 1]) == (a[k + 1] > a[k]))) good = false;
        }
        if (good) best = max(best, j - i + 1);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{9,4,2,10,7,8,8,1,9}; ok &= Solution().maxTurbulenceSize(a) == 5; }
    { vector<int> a{4,8,12,16}; ok &= Solution().maxTurbulenceSize(a) == 2; }
    { vector<int> a{100}; ok &= Solution().maxTurbulenceSize(a) == 1; }
    if (!ok) { cout << "FAIL 978 examples\n"; return 0; }
    mt19937 rng(9);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 4;
        if (Solution().maxTurbulenceSize(a) != brute(a)) { ok = false; break; }
    }
    cout << (ok ? "OK 978" : "FAIL 978 brute") << "\n";
}
