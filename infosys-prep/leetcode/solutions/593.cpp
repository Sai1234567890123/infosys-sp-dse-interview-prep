// LC 593 Valid Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long d2(vector<int>& a, vector<int>& b) {     // squared distance, no floating point
        long long dx = a[0] - b[0], dy = a[1] - b[1];
        return dx * dx + dy * dy;
    }
public:
    bool validSquare(vector<int>& p1, vector<int>& p2, vector<int>& p3, vector<int>& p4) {
        vector<long long> d = {d2(p1,p2), d2(p1,p3), d2(p1,p4), d2(p2,p3), d2(p2,p4), d2(p3,p4)};
        sort(d.begin(), d.end());
        // square: 4 equal positive sides and 2 equal diagonals, diagonal^2 = 2 * side^2
        return d[0] > 0 && d[0] == d[3] && d[4] == d[5] && d[4] == 2 * d[0];
    }
};
// ---- tests ----
bool brute(vector<vector<int>> p) {   // try every cyclic order and check sides equal + right angles
    vector<int> idx{0,1,2,3};
    do {
        bool good = true; long long side = -1;
        for (int i = 0; i < 4; i++) {
            auto &a = p[idx[i]], &b = p[idx[(i+1)%4]], &c = p[idx[(i+2)%4]];
            long long ux = b[0]-a[0], uy = b[1]-a[1], vx = c[0]-b[0], vy = c[1]-b[1];
            long long s = ux*ux + uy*uy;
            if (s == 0 || (side >= 0 && s != side) || ux*vx + uy*vy != 0) good = false;
            side = s;
        }
        if (good) return true;
    } while (next_permutation(idx.begin(), idx.end()));
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{0,0}, b{1,1}, c{1,0}, d{0,1}; ok &= Solution().validSquare(a,b,c,d) == true; }
    { vector<int> a{0,0}, b{1,1}, c{1,0}, d{0,12}; ok &= Solution().validSquare(a,b,c,d) == false; }
    { vector<int> a{1,0}, b{-1,0}, c{0,1}, d{0,-1}; ok &= Solution().validSquare(a,b,c,d) == true; }
    mt19937 rng(593);
    for (int it = 0; it < 3000 && ok; it++) {
        vector<vector<int>> p(4); for (auto &v : p) v = {(int)(rng() % 4), (int)(rng() % 4)};
        if (Solution().validSquare(p[0],p[1],p[2],p[3]) != brute(p)) { ok = false; cout << "FAIL 593 brute\n"; }
    }
    cout << (ok ? "OK 593" : "FAIL 593") << "\n";
}
