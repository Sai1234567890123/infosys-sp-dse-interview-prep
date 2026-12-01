// LC 2105 Watering Plants II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumRefill(vector<int>& plants, int capacityA, int capacityB) {
        int i = 0, j = (int)plants.size() - 1, refills = 0;
        long long a = capacityA, b = capacityB;   // current water in each can
        while (i < j) {
            if (a < plants[i]) { a = capacityA; refills++; }   // Alice refills only when short
            a -= plants[i++];
            if (b < plants[j]) { b = capacityB; refills++; }
            b -= plants[j--];
        }
        if (i == j) {   // middle plant: whoever has more water (Alice on tie)
            if (max(a, b) < plants[i]) refills++;
        }
        return refills;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> p{2,2,3,3}; if (Solution().minimumRefill(p, 5, 5) != 1) { ok = false; cout << "FAIL 2105 ex1\n"; } }
    { vector<int> p{2,2,3,3}; if (Solution().minimumRefill(p, 3, 4) != 2) { ok = false; cout << "FAIL 2105 ex2\n"; } }
    { vector<int> p{5}; if (Solution().minimumRefill(p, 10, 8) != 0) { ok = false; cout << "FAIL 2105 ex3\n"; } }
    if (ok) cout << "OK 2105\n";
}
