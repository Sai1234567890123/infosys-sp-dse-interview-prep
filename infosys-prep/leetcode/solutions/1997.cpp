// LC 1997 First Day Where You Have Been in All the Rooms
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int firstDayBeenInAllRooms(vector<int>& nextVisit) {
        const long long MOD = 1e9 + 7;
        int n = nextVisit.size();
        vector<long long> dp(n, 0);   // dp[i] = day of the first visit to room i
        for (int i = 0; i + 1 < n; i++) {
            // first visit to i (odd count) sends us back to j = nextVisit[i]; getting from j back to i
            // repeats the same walk, taking dp[i] - dp[j] days; then one more day to reach i+1
            int j = nextVisit[i];
            dp[i + 1] = ((2 * dp[i] - dp[j] + 2) % MOD + MOD) % MOD;
        }
        return dp[n - 1];
    }
};
// ---- tests ----
long long brute(const vector<int>& nv) {
    int n = nv.size(); vector<long long> cnt(n, 0); int seen = 0, room = 0;
    for (long long day = 0; ; day++) {
        if (cnt[room]++ == 0) seen++;
        if (seen == n) return day;
        room = (cnt[room] % 2 == 1) ? nv[room] : (room + 1) % n;
    }
}
int main() {
    bool ok = true;
    { vector<int> a{0,0}; ok &= Solution().firstDayBeenInAllRooms(a) == 2; }
    { vector<int> a{0,0,2}; ok &= Solution().firstDayBeenInAllRooms(a) == 6; }
    { vector<int> a{0,1,2,0}; ok &= Solution().firstDayBeenInAllRooms(a) == 6; }
    if (!ok) { cout << "FAIL 1997 examples\n"; return 0; }
    mt19937 rng(89);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 12; vector<int> a(n); for (int i = 0; i < n; i++) a[i] = rng() % (i + 1);
        if (Solution().firstDayBeenInAllRooms(a) != brute(a) % 1000000007) { ok = false; break; }
    }
    cout << (ok ? "OK 1997" : "FAIL 1997 brute") << "\n";
}
