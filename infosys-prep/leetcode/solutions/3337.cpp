// LC 3337 Total Characters in String After Transformations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1000000007LL;
    using Mat = vector<vector<long long>>;
    static Mat mul(const Mat& A, const Mat& B) {
        Mat C(26, vector<long long>(26, 0));
        for (int i = 0; i < 26; i++)
            for (int k = 0; k < 26; k++) {
                if (!A[i][k]) continue;
                for (int j = 0; j < 26; j++) C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        return C;
    }
public:
    int lengthAfterTransformations(string s, int t, vector<int>& nums) {
        // M[c][d] = how many d's one c turns into in one transformation
        Mat M(26, vector<long long>(26, 0));
        for (int c = 0; c < 26; c++)
            for (int j = 1; j <= nums[c]; j++) M[c][(c + j) % 26]++;
        Mat R(26, vector<long long>(26, 0));                 // R = M^t by fast exponentiation
        for (int i = 0; i < 26; i++) R[i][i] = 1;
        for (long long e = t; e > 0; e >>= 1) {
            if (e & 1) R = mul(R, M);
            M = mul(M, M);
        }
        vector<long long> cnt(26, 0);
        for (char c : s) cnt[c - 'a']++;
        long long ans = 0;
        for (int c = 0; c < 26; c++)                         // each starting c becomes sum_d R[c][d] chars
            for (int d = 0; d < 26; d++) ans = (ans + cnt[c] * R[c][d]) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
int brute(const string& s, int t, vector<int>& nums) {   // step-by-step letter counts
    const long long MOD = 1000000007LL; vector<long long> c(26, 0); for (char ch : s) c[ch - 'a']++;
    for (int step = 0; step < t; step++) { vector<long long> d(26, 0); for (int x = 0; x < 26; x++) for (int j = 1; j <= nums[x]; j++) d[(x + j) % 26] = (d[(x + j) % 26] + c[x]) % MOD; c = d; }
    long long r = 0; for (auto v : c) r = (r + v) % MOD; return r;
}
int main() {
    bool ok = true;
    { vector<int> n(26, 1); n[25] = 2; ok &= Solution().lengthAfterTransformations("abcyy", 2, n) == 7; }
    { vector<int> n(26, 2); ok &= Solution().lengthAfterTransformations("azbk", 1, n) == 8; }
    if (!ok) { cout << "FAIL 3337 examples\n"; return 0; }
    mt19937 rng(101);
    for (int it = 0; it < 300; it++) {
        int len = 1 + rng() % 8; string s; for (int i = 0; i < len; i++) s += char('a' + rng() % 26);
        vector<int> n(26); for (auto &x : n) x = 1 + rng() % 25; int t = 1 + rng() % 60;
        if (Solution().lengthAfterTransformations(s, t, n) != brute(s, t, n)) { cout << "FAIL 3337 brute\n"; return 0; }
    }
    cout << "OK 3337\n";
}
