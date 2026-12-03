// LC 2079 Watering Plants
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int wateringPlants(vector<int>& plants, int capacity) {
        int steps = 0, water = capacity;
        for (int i = 0; i < (int)plants.size(); i++) {
            if (water < plants[i]) {      // go back to river (at -1) from i-1 and return to i-1
                steps += 2 * i;
                water = capacity;
            }
            steps += 1;                   // step from i-1 to i
            water -= plants[i];
        }
        return steps;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> p{2,2,3,3}; ok &= Solution().wateringPlants(p, 5) == 14; }
    { vector<int> p{1,1,1,4,2,3}; ok &= Solution().wateringPlants(p, 4) == 30; }
    { vector<int> p{7,7,7,7,7,7,7}; ok &= Solution().wateringPlants(p, 8) == 49; }
    cout << (ok ? "OK 2079" : "FAIL 2079") << "\n";
}
