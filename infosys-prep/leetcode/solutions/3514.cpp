// LC 3514 Number of Unique XOR Triplets II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        const int M = 2048;                   // values <= 1500 < 2^11, so every XOR is < 2048
        int n = nums.size();
        vector<bool> pair_(M, false), trip(M, false);
        for (int i = 0; i < n; i++)           // all a^b with i <= j (i == j gives 0)
            for (int j = i; j < n; j++) pair_[nums[i] ^ nums[j]] = true;
        for (int p = 0; p < M; p++) if (pair_[p])
            for (int x : nums) trip[p ^ x] = true; // index order does not matter for the value set
        return count(trip.begin(), trip.end(), true);
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    set<int> s; int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) for (int k = j; k < n; k++) s.insert(a[i] ^ a[j] ^ a[k]);
    return s.size();
}
int main() {
    bool ok = true;
    vector<int> a = {1,3}, b = {6,7,8,9};
    if (Solution().uniqueXorTriplets(a) != 2) { ok = false; cout << "FAIL 3514 ex1\n"; }
    if (Solution().uniqueXorTriplets(b) != 4) { ok = false; cout << "FAIL 3514 ex2\n"; }
    mt19937 rng(7);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 1500 + 1;
        if (Solution().uniqueXorTriplets(v) != brute(v)) { ok = false; cout << "FAIL 3514 brute\n"; break; }
    }
    if (ok) cout << "OK 3514\n";
}
