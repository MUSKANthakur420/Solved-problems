class Solution {
public:
    int minimumCost(string target, vector<string>& words, vector<int>& cost) {
        int n = target.size();
        vector<long long> h1(n + 1, 0), h2(n + 1, 0), p1(n + 1, 1),
            p2(n + 1, 1);
        long long m1 = 1000000007;
        long long m2 = 1000000009;
        int base = 131;
        for (int i = 0; i < n; i++) {
            h1[i + 1] = (h1[i] * base + (target[i] - 'a' + 1)) % m1;
            h2[i + 1] = (h2[i] * base + (target[i] - 'a' + 1)) % m2;
            p1[i + 1] = (p1[i] * base) % m1;
            p2[i + 1] = (p2[i] * base) % m2;
        }
        map<int, unordered_map<long long, int>> mp;
        for (int i = 0; i < words.size(); i++) {
            long long a = 0, b = 0;
            for (auto ch : words[i]) {
                a = (a * base + (ch - 'a' + 1)) % m1;
                b = (b * base + (ch - 'a' + 1)) % m2;
            }
            int size = words[i].size();
            long long key = (a << 32 | b);
            if (!mp[size].count(key))
                mp[size][key] = cost[i];
            else
                mp[size][key] = min((int)mp[size][key], (int)cost[i]);
        }
        vector<long long> dp(n + 1, 1e18);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (auto& [len, m] : mp) {
                if (len > i)
                    continue;
                if (dp[i - len] == 1e18)
                    continue;
                long long a = (h1[i] - h1[i - len] * p1[len] % m1 + m1) % m1;
                long long b = (h2[i] - h2[i - len] * p2[len] % m2 + m2) % m2;
                auto it = m.find(a << 32 | b);
                if (it != m.end())
                    dp[i] = min(dp[i - len] + it->second, dp[i]);
            }
        }
        return dp[n] == 1e18 ? -1 : dp[n];
    }
};