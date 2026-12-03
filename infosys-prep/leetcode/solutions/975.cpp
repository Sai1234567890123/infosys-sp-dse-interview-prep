// LC 975 Odd Even Jump
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int oddEvenJumps(vector<int>& arr) {
        int n = arr.size();
        // odd[i]  = can reach the end from i when the NEXT jump is odd-numbered
        // even[i] = same when the next jump is even-numbered
        vector<char> odd(n, 0), even(n, 0);
        odd[n - 1] = even[n - 1] = 1;
        map<int, int> seen;                  // value -> smallest index to the right with that value
        seen[arr[n - 1]] = n - 1;
        int good = 1;
        for (int i = n - 2; i >= 0; i--) {
            auto it = seen.lower_bound(arr[i]);              // odd jump: smallest value >= arr[i]
            if (it != seen.end()) odd[i] = even[it->second];
            it = seen.upper_bound(arr[i]);                   // even jump: largest value <= arr[i]
            if (it != seen.begin()) { --it; even[i] = odd[it->second]; }
            seen[arr[i]] = i;                                // overwrite: smaller index wins ties
            good += odd[i];                                  // the first jump is odd
        }
        return good;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), c = 0;
    for (int s = 0; s < n; s++) {
        int i = s, step = 1;
        while (i != n - 1) {
            int nx = -1;
            for (int j = i + 1; j < n; j++) {
                if (step % 2 == 1) { if (a[j] >= a[i] && (nx == -1 || a[j] < a[nx])) nx = j; }
                else { if (a[j] <= a[i] && (nx == -1 || a[j] > a[nx])) nx = j; }
            }
            if (nx == -1) break;
            i = nx; step++;
        }
        if (i == n - 1) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().oddEvenJumps(a); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({10,13,12,14,15}, 2);
    chk({2,3,1,1,4}, 3);
    chk({5,1,3,4,2}, 3);
    mt19937 rng(59);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 6;
        chk(a, brute(a));
    }
    cout << (ok ? "OK 975" : "FAIL 975") << "\n";
}
