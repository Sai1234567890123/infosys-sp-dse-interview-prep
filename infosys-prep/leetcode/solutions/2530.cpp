// LC 2530 Maximal Score After Applying K Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxKelements(vector<int>& nums, int k) {
        priority_queue<int> pq(nums.begin(), nums.end());   // max-heap
        long long score = 0;
        while (k--) {
            int x = pq.top(); pq.pop();        // taking the largest value now never hurts later choices
            score += x;
            pq.push((x + 2) / 3);              // ceil(x / 3)
        }
        return score;
    }
};
// ---- tests ----
long long brute(vector<int> a, int k) {
    if (k == 0) return 0;
    long long best = 0;
    for (size_t i = 0; i < a.size(); i++) {
        int x = a[i];
        a[i] = (x + 2) / 3;
        best = max(best, x + brute(a, k - 1));
        a[i] = x;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, long long want, const char* tag) {
        long long r = Solution().maxKelements(a, k);
        if (r != want) { ok = false; cout << "FAIL 2530 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({10,10,10,10,10}, 5, 50, "ex1");
    chk({1,10,3,3,3}, 3, 17, "ex2");
    mt19937 rng(59);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 4, k = 1 + rng() % 5;
        vector<int> a(n); for (auto& x : a) x = 1 + rng() % 40;
        chk(a, k, brute(a, k), "brute");
    }
    cout << (ok ? "OK 2530" : "FAIL 2530") << "\n";
}
