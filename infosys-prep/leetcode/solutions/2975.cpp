// LC 2975 Maximum Square Area by Removing Fences From a Field
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximizeSquareArea(int m, int n, vector<int>& hFences, vector<int>& vFences) {
        hFences.push_back(1); hFences.push_back(m);    // borders are fences too
        vFences.push_back(1); vFences.push_back(n);
        unordered_set<int> hGaps;                      // every height we can get by keeping 2 fences
        for (int i = 0; i < (int)hFences.size(); i++)
            for (int j = i + 1; j < (int)hFences.size(); j++) hGaps.insert(abs(hFences[i] - hFences[j]));
        long long best = -1;
        for (int i = 0; i < (int)vFences.size(); i++)
            for (int j = i + 1; j < (int)vFences.size(); j++) {
                int w = abs(vFences[i] - vFences[j]);
                if (w > best && hGaps.count(w)) best = w;  // same side length both ways -> square
            }
        if (best < 0) return -1;
        return (int)(best * best % 1000000007LL);      // side <= 1e9, square fits in long long
    }
};
// ---- tests ----
int brute(int m, int n, vector<int> h, vector<int> v) {
    h.push_back(1); h.push_back(m); v.push_back(1); v.push_back(n); long long b = -1;
    for (int a : h) for (int c : h) for (int x : v) for (int y : v) if (c > a && y > x && c - a == y - x) b = max(b, (long long)(c - a));
    return b < 0 ? -1 : (int)(b * b % 1000000007LL);
}
int main() {
    bool ok = true;
    { vector<int> h{2,3}, v{2}; ok &= Solution().maximizeSquareArea(4,3,h,v) == 4; }
    { vector<int> h{2}, v{4}; ok &= Solution().maximizeSquareArea(6,7,h,v) == -1; }
    mt19937 rng(11);
    for (int t = 0; t < 300 && ok; t++) {
        int m = 3 + rng() % 8, n = 3 + rng() % 8; set<int> hs, vs;
        int a = 1 + rng() % (m - 2), b = 1 + rng() % (n - 2);
        while ((int)hs.size() < a) hs.insert(2 + rng() % (m - 2));
        while ((int)vs.size() < b) vs.insert(2 + rng() % (n - 2));
        vector<int> h(hs.begin(), hs.end()), v(vs.begin(), vs.end());
        int e = brute(m,n,h,v); ok &= Solution().maximizeSquareArea(m,n,h,v) == e;
    }
    { vector<int> h{2}, v{2}; ok &= Solution().maximizeSquareArea(1000000000,1000000000,h,v) == (int)((999999999LL*999999999LL) % 1000000007LL); }
    puts(ok ? "OK 2975" : "FAIL 2975");
}
