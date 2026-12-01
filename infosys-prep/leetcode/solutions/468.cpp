// LC 468 Validate IP Address
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<string> split(const string& s, char d) {   // keeps empty parts
        vector<string> parts; string cur;
        for (char c : s) { if (c == d) { parts.push_back(cur); cur.clear(); } else cur += c; }
        parts.push_back(cur);
        return parts;
    }
    bool v4(const string& s) {
        auto p = split(s, '.');
        if (p.size() != 4) return false;
        for (auto& x : p) {
            if (x.empty() || x.size() > 3) return false;
            if (x.size() > 1 && x[0] == '0') return false;    // no leading zeros
            for (char c : x) if (!isdigit(c)) return false;
            if (stoi(x) > 255) return false;
        }
        return true;
    }
    bool v6(const string& s) {
        auto p = split(s, ':');
        if (p.size() != 8) return false;
        for (auto& x : p) {
            if (x.empty() || x.size() > 4) return false;      // 1..4 hex digits
            for (char c : x) if (!isxdigit(c)) return false;
        }
        return true;
    }
public:
    string validIPAddress(string queryIP) {
        if (v4(queryIP)) return "IPv4";
        if (v6(queryIP)) return "IPv6";
        return "Neither";
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.validIPAddress("172.16.254.1") == "IPv4";
    ok &= sol.validIPAddress("2001:0db8:85a3:0:0:8A2E:0370:7334") == "IPv6";
    ok &= sol.validIPAddress("256.256.256.256") == "Neither";
    ok &= sol.validIPAddress("192.168.01.1") == "Neither";
    ok &= sol.validIPAddress("1.1.1.1.") == "Neither";
    ok &= sol.validIPAddress("2001:0db8:85a3::8A2E:037j:7334") == "Neither";
    ok &= sol.validIPAddress("02001:0db8:85a3:0000:0000:8a2e:0370:7334") == "Neither";
    ok &= sol.validIPAddress("2001:0db8:85a3:0:0:8A2E:0370:7334:") == "Neither";
    ok &= sol.validIPAddress("1e1.4.5.6") == "Neither";
    puts(ok ? "OK 468" : "FAIL 468");
}
