class Solution {
public:
    map<string, bool> mp;
    bool solve(string a, string b) {
        if (a == b) {
            return true;
        }
        if (a.size() != b.size())
            return false;
        string a1 = a;
        string b1 = b;
        sort(a1.begin(), a1.end());
        sort(b1.begin(), b1.end());
        if (a1 != b1)
            return false;
        string key = a + '*' + b;
        if (mp.count(key))
            return mp[key];
        for (int i = 1; i < a.size(); i++) {
            bool same = solve(a.substr(0, i), b.substr(0, i)) &&
                        solve(a.substr(i), b.substr(i));
            bool rev = solve(a.substr(0, i), b.substr(a.size() - i)) &&
                       solve(a.substr(i), b.substr(0, a.size() - i));
            if (same || rev)
                return mp[key] = true;
        }
        return mp[key] = false;
    }
    bool isScramble(string s1, string s2) { return solve(s1, s2); }
};