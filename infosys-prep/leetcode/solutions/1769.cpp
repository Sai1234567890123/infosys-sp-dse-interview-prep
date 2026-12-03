// LC 1769 Minimum Number of Operations to Move All Balls to Each Box
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minOperations(string boxes) {
        int n = boxes.size();
        vector<int> ans(n, 0);
        int balls = 0, cost = 0;                 // left-to-right: balls seen so far and their total cost
        for (int i = 0; i < n; i++) {
            ans[i] += cost;
            balls += boxes[i] - '0';
            cost += balls;                       // every ball on the left moves one more step
        }
        balls = 0; cost = 0;                     // same from the right
        for (int i = n - 1; i >= 0; i--) {
            ans[i] += cost;
            balls += boxes[i] - '0';
            cost += balls;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().minOperations("110") == vector<int>{1,1,3};
    ok &= Solution().minOperations("001011") == vector<int>{11,8,5,4,3,4};
    mt19937 rng(83);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 15; string b(n, '0'); for (auto& c : b) c = char('0' + rng() % 2);
        vector<int> exp(n, 0); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (b[j] == '1') exp[i] += abs(i - j);
        if (Solution().minOperations(b) != exp) ok = false;
    }
    cout << (ok ? "OK 1769" : "FAIL 1769") << "\n";
}
