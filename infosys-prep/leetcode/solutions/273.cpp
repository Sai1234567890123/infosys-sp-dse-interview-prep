// LC 273 Integer to English Words
#include <bits/stdc++.h>
using namespace std;
class Solution {
    const vector<string> below20 = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten",
        "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
    const vector<string> tens = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
    // words for 1..999, each word followed by a space
    string chunk(int x) {
        string r;
        if (x >= 100) { r += below20[x / 100] + " Hundred "; x %= 100; }
        if (x >= 20) { r += tens[x / 10] + " "; x %= 10; }
        if (x > 0) r += below20[x] + " ";
        return r;
    }
public:
    string numberToWords(int num) {
        if (num == 0) return "Zero";
        const string scale[] = {"", "Thousand ", "Million ", "Billion "};
        string res;
        for (int i = 0; num > 0; i++, num /= 1000) {  // groups of three digits, lowest first
            int part = num % 1000;
            if (part) res = chunk(part) + scale[i] + res;   // skip empty groups (no "Zero Thousand")
        }
        res.pop_back();                               // drop the trailing space
        return res;
    }
};
// ---- tests ----
int main() {
    bool good = true;
    auto check = [&](int x, string exp) {
        string got = Solution().numberToWords(x);
        if (got != exp) { good = false; printf("FAIL 273 %d -> [%s]\n", x, got.c_str()); }
    };
    check(123, "One Hundred Twenty Three");
    check(12345, "Twelve Thousand Three Hundred Forty Five");
    check(1234567, "One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven");
    // extra hand cases
    check(0, "Zero");
    check(20, "Twenty");
    check(100, "One Hundred");
    check(1000000, "One Million");
    check(1000010, "One Million Ten");
    check(50868, "Fifty Thousand Eight Hundred Sixty Eight");
    check(2147483647, "Two Billion One Hundred Forty Seven Million Four Hundred Eighty Three Thousand Six Hundred Forty Seven");
    if (good) puts("OK 273");
}
