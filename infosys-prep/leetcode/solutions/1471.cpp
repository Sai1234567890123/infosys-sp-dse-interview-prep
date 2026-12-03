// LC 1471 The k Strongest Values in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getStrongest(vector<int>& arr, int k) {
        sort(arr.begin(), arr.end());
        int m = arr[(arr.size() - 1) / 2];           // the centre (lower median)
        int l = 0, r = arr.size() - 1;
        vector<int> res;
        // the strongest remaining value is always at one of the two ends
        while ((int)res.size() < k) {
            if (arr[r] - m >= m - arr[l]) res.push_back(arr[r--]);   // tie -> larger value wins
            else res.push_back(arr[l++]);
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, int k) {
    vector<int> s = a; sort(s.begin(), s.end()); int m = s[(s.size() - 1) / 2];
    sort(a.begin(), a.end(), [&](int x, int y) { return abs(x - m) != abs(y - m) ? abs(x - m) > abs(y - m) : x > y; });
    a.resize(k); sort(a.begin(), a.end()); return a;
}
int main() {
    bool ok = true;
    auto run = [](vector<int> a, int k) { auto r = Solution().getStrongest(a, k); sort(r.begin(), r.end()); return r; };
    ok &= run({1,2,3,4,5}, 2) == vector<int>({1,5});
    ok &= run({1,1,3,5,5}, 2) == vector<int>({5,5});
    ok &= run({6,7,11,7,6,8}, 5) == vector<int>({6,6,7,8,11});
    mt19937 rng(79);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 15) - 7;
        int k = 1 + rng() % n;
        if (run(a, k) != brute(a, k)) ok = false;
    }
    cout << (ok ? "OK 1471" : "FAIL 1471") << "\n";
}
