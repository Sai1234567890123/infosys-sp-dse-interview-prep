// LC 825 Friends Of Appropriate Ages
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numFriendRequests(vector<int>& ages) {
        long long cnt[121] = {0};                       // people per age
        for (int a : ages) cnt[a]++;
        long long total = 0;
        for (int ax = 1; ax <= 120; ax++) {
            if (!cnt[ax]) continue;
            for (int ay = 1; ay <= ax; ay++) {          // y older than x never gets a request
                if (2 * ay <= ax + 14) continue;        // ay <= 0.5*ax + 7, kept in integers
                // the third rule (ay > 100 && ax < 100) is implied by ay <= ax
                if (ax == ay) total += cnt[ax] * (cnt[ax] - 1);   // same age: not to oneself
                else total += cnt[ax] * cnt[ay];
            }
        }
        return total;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long c = 0; int n = a.size();
    for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) if (x != y) {
        bool no = (a[y] <= 0.5 * a[x] + 7) || (a[y] > a[x]) || (a[y] > 100 && a[x] < 100);
        if (!no) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{16,16}; ok &= Solution().numFriendRequests(a) == 2; }
    { vector<int> a{16,17,18}; ok &= Solution().numFriendRequests(a) == 2; }
    { vector<int> a{20,30,100,110,120}; ok &= Solution().numFriendRequests(a) == 3; }
    mt19937 rng(24);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 120;
        if (rng() % 2) for (auto& x : a) x = 10 + rng() % 15;
        if (Solution().numFriendRequests(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 825" : "FAIL 825") << "\n";
}
