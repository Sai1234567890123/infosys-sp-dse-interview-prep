// LC 2271 Maximum White Tiles Covered by a Carpet
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen) {
        sort(tiles.begin(), tiles.end());
        int n = tiles.size(), j = 0;
        long long full = 0, best = 0;             // full = tiles of segments i..j-1 fully covered
        for (int i = 0; i < n; i++) {             // an optimal carpet can start at some segment's left end
            long long end = (long long)tiles[i][0] + carpetLen - 1;
            while (j < n && tiles[j][1] <= end) { full += tiles[j][1] - tiles[j][0] + 1; j++; }
            long long partial = (j < n && tiles[j][0] <= end) ? end - tiles[j][0] + 1 : 0;   // cut segment
            best = max(best, full + partial);
            if (j > i) full -= tiles[i][1] - tiles[i][0] + 1;   // slide: segment i leaves the window
            else j = i + 1;                       // carpet did not even cover segment i fully
        }
        return (int)best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& t, int len) {
    vector<int> white(80, 0); for (auto& s : t) for (int x = s[0]; x <= s[1]; x++) white[x] = 1;
    int best = 0;
    for (int st = 0; st < 80; st++) { int c = 0; for (int x = st; x < st + len && x < 80; x++) c += white[x]; best = max(best, c); }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> t{{1,5},{10,11},{12,18},{20,25},{30,32}}; ok &= Solution().maximumWhiteTiles(t, 10) == 9; }
    { vector<vector<int>> t{{10,11},{1,1}}; ok &= Solution().maximumWhiteTiles(t, 2) == 2; }
    mt19937 rng(47);
    for (int it = 0; it < 500 && ok; it++) {
        vector<vector<int>> t; int x = 1 + rng() % 3;
        while (true) { int l = x, r = l + rng() % 5; if (r > 40) break; t.push_back({l, r}); x = r + 1 + rng() % 4; }
        if (t.empty()) continue;
        shuffle(t.begin(), t.end(), rng);
        int len = 1 + rng() % 15; vector<vector<int>> t2 = t;
        if (Solution().maximumWhiteTiles(t2, len) != brute(t, len)) ok = false;
    }
    cout << (ok ? "OK 2271" : "FAIL 2271") << "\n";
}
