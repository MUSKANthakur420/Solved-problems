#define mod 1000000007
class Solution {
public:
    vector<vector<int>> dp;
    int solve(int i, int indx, vector<string>& words,
              map<int, map<int, int>>& mp, string& target) {
        if (indx == target.size())
            return 1;
        if (indx > target.size() || i > words[0].size())
            return 0;
        if (dp[i][indx] != -1)
            return dp[i][indx];
        long long ans = 0;
        for (int col = i; col < words[0].size(); col++) {
            if (mp.count(target[indx] - 'a') &&
                mp[target[indx] - 'a'].count(col)) {
                ans = (ans + 1LL * mp[target[indx] - 'a'][col] *
                                 solve(col + 1, indx + 1, words, mp, target)) %
                      mod;
            }
        }
        return dp[i][indx] = ans % mod;
    }
    int numWays(vector<string>& words, string target) {
        map<int, map<int, int>> mp;
        dp.assign(target.size() + 1, vector<int>(words[0].size() + 1, 0));
        for (int i = 0; i < words.size(); i++) {
            for (int col = 0; col < words[i].size(); col++) {
                mp[words[i][col] - 'a'][col]++;
            }
        }
        for (int i = 0; i <= words[0].size(); i++) {
            dp[target.size()][i] = 1;
        }
        for (int indx = target.size() - 1; indx >= 0; indx--) {
            for (int i = words[0].size() - 1; i >= 0; i--) {
                dp[indx][i] = dp[indx][i + 1];
                if (mp.count(target[indx] - 'a') &&
                    mp[target[indx] - 'a'].count(i))
                    dp[indx][i] =
                        (dp[indx][i] + 1LL * mp[target[indx] - 'a'][i] *
                                           dp[indx + 1][i + 1]) %
                        mod;
            }
        }
        return dp[0][0];
    }
};