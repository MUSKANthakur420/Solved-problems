#define mod 1000000007
class Solution {
public:
    vector<vector<int>> dp;
    int solve(int prefix, int cnt, int j, vector<vector<int>>& r) {
        if (prefix == 0)
            return cnt == 0;
        if (j >= 0 && prefix == r[j][0]) {
            if (r[j][1] != cnt)
                return 0;
            --j;
        }
        if (dp[prefix][cnt] != -1)
            return dp[prefix][cnt];
        int ans = 0;
        for (int i = 0; i <= min(prefix, cnt); i++) {
            ans = (ans + solve(prefix - 1, cnt - i, j, r)) % mod;
        }
        return dp[prefix][cnt] = ans;
    }
    int numberOfPermutations(int n, vector<vector<int>>& r) {
        sort(r.begin(), r.end());
        dp.assign(n + 1, vector<int>(401, -1));
        return solve(n - 1, r.back()[1], r.size() - 1, r);
    }
};