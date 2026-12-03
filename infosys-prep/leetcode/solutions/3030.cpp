// LC 3030 Find the Grid of Region Average
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> resultGrid(vector<vector<int>>& image, int threshold) {
        int m = image.size(), n = image[0].size();
        vector<vector<int>> sum(m, vector<int>(n, 0)), cnt(m, vector<int>(n, 0));
        for (int r = 0; r + 2 < m; r++)
            for (int c = 0; c + 2 < n; c++) {
                bool region = true; int total = 0;
                for (int i = r; i < r + 3 && region; i++)
                    for (int j = c; j < c + 3; j++) {
                        total += image[i][j];
                        if (j + 1 < c + 3 && abs(image[i][j] - image[i][j+1]) > threshold) { region = false; break; }
                        if (i + 1 < r + 3 && abs(image[i][j] - image[i+1][j]) > threshold) { region = false; break; }
                    }
                if (!region) continue;
                int avg = total / 9;                                  // region average, rounded down
                for (int i = r; i < r + 3; i++)
                    for (int j = c; j < c + 3; j++) { sum[i][j] += avg; cnt[i][j]++; }
            }
        vector<vector<int>> res(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) res[i][j] = cnt[i][j] ? sum[i][j] / cnt[i][j] : image[i][j];
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> a{{5,6,7,10},{8,9,10,10},{11,12,13,10}}, b{{10,20,30},{15,25,35},{20,30,40},{25,35,45}}, c{{5,6,7},{8,9,10},{11,12,13}};
    ok &= Solution().resultGrid(a, 3) == vector<vector<int>>({{9,9,9,9},{9,9,9,9},{9,9,9,9}});
    ok &= Solution().resultGrid(b, 12) == vector<vector<int>>({{25,25,25},{27,27,27},{27,27,27},{30,30,30}});
    ok &= Solution().resultGrid(c, 1) == vector<vector<int>>({{5,6,7},{8,9,10},{11,12,13}});
    cout << (ok ? "OK 3030" : "FAIL 3030") << "\n";
}
