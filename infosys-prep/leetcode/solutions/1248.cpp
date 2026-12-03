// LC 1248 Count Number of Nice Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        // prefix count of odd numbers; subarray (j, i] is nice iff odd[i] - odd[j] == k
        vector<int> freq(nums.size() + 1, 0);
        freq[0] = 1;                     // empty prefix
        int odd = 0, count = 0;
        for (int x : nums) {
            odd += x & 1;
            if (odd >= k) count += freq[odd - k];   // earlier prefixes with exactly k fewer odds
            freq[odd]++;
        }
        return count;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int c = 0;
    for (size_t i = 0; i < a.size(); i++) { int o = 0; for (size_t j = i; j < a.size(); j++) { o += a[j] & 1; if (o == k) c++; } }
    return c;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,int>> ex = {{{1,1,2,1,1},3,2},{{2,4,6},1,0},{{2,2,2,1,2,2,1,2,2,2},2,16}};
    for (auto& [v, k, e] : ex) if (Solution().numberOfSubarrays(v, k) != e) { ok = false; printf("FAIL 1248 example\n"); }
    mt19937 rng(30);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%12+1); for (auto& x : v) x = rng()%5+1; int k = rng()%v.size()+1;
        if (Solution().numberOfSubarrays(v, k) != brute(v, k)) { ok = false; printf("FAIL 1248 brute\n"); break; }
    }
    if (ok) printf("OK 1248\n");
}
