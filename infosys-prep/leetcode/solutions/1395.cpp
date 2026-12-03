// LC 1395 Count Number of Teams
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numTeams(vector<int>& rating) {
        int n = rating.size(), ans = 0;
        for (int j = 0; j < n; j++) {                  // j = middle soldier
            int lessL = 0, moreL = 0, lessR = 0, moreR = 0;
            for (int i = 0; i < j; i++) (rating[i] < rating[j] ? lessL : moreL)++;
            for (int k = j + 1; k < n; k++) (rating[k] < rating[j] ? lessR : moreR)++;
            ans += lessL * moreR + moreL * lessR;      // increasing + decreasing teams
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().numTeams(a) != e) ok = false, cout << "FAIL 1395 ex\n"; };
    chk({2,5,3,4,1}, 3); chk({2,1,3}, 0); chk({1,2,3,4}, 4);
    mt19937 rng(9);
    for (int t = 0; t < 300; t++) {
        int n = rng()%8+3; vector<int> a(n); iota(a.begin(), a.end(), 1); shuffle(a.begin(), a.end(), rng);
        int c = 0; for (int i = 0; i < n; i++) for (int j = i+1; j < n; j++) for (int k = j+1; k < n; k++) c += (a[i]<a[j]&&a[j]<a[k]) || (a[i]>a[j]&&a[j]>a[k]);
        if (Solution().numTeams(a) != c) { ok = false; cout << "FAIL 1395 brute\n"; break; }
    }
    if (ok) cout << "OK 1395\n";
}
