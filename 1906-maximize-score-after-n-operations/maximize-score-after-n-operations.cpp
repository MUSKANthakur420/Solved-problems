class Solution {
public:
    vector<vector<int>> dp;
    int solve(int mask, int k, vector<int>& nums) {
        if (k == 0)
            return 0;
        if (k < 0)
            return -1e9;
        if (dp[mask][k] != -1)
            return dp[mask][k];
        int take = -1e9;
        for (int indx = 0; indx < nums.size(); indx++) {
            if (mask & (1 << indx))
                continue;
            for (int j = 0; j < nums.size(); j++) {
                if (indx == j || (mask & (1 << j)))
                    continue;
                int newmask = mask;
                newmask |= (1 << indx);
                newmask |= (1 << j);
                take = max(take, k * gcd(nums[indx], nums[j]) +
                                     solve(newmask, k - 1, nums));
            }
        }
        return dp[mask][k] = take;
    }
    int maxScore(vector<int>& nums) {
        dp.assign((1 << 16) - 1, vector<int>(nums.size() / 2 + 1, -1));
        return solve(0, nums.size() / 2, nums);
    }
};