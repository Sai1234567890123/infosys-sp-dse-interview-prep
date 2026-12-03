// LC 1333 Filter Restaurants by Vegan-Friendly, Price and Distance
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> filterRestaurants(vector<vector<int>>& restaurants, int veganFriendly, int maxPrice, int maxDistance) {
        vector<pair<int, int>> keep;                 // (rating, id)
        for (auto& r : restaurants) {
            if (veganFriendly == 1 && r[2] == 0) continue;   // vegan filter only applies when asked
            if (r[3] > maxPrice || r[4] > maxDistance) continue;
            keep.push_back({r[1], r[0]});
        }
        sort(keep.rbegin(), keep.rend());            // rating desc, then id desc
        vector<int> ids;
        for (auto& p : keep) ids.push_back(p.second);
        return ids;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> r{{1,4,1,40,10},{2,8,0,50,5},{3,8,1,30,4},{4,10,0,10,3},{5,1,1,15,1}};
    ok &= Solution().filterRestaurants(r, 1, 50, 10) == vector<int>({3,1,5});
    ok &= Solution().filterRestaurants(r, 0, 50, 10) == vector<int>({4,3,2,1,5});
    ok &= Solution().filterRestaurants(r, 0, 30, 3) == vector<int>({4,5});
    cout << (ok ? "OK 1333" : "FAIL 1333") << "\n";
}
