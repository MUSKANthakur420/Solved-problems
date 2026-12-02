class Solution {
public:
    int maxTotalReward(vector<int>& arr) {
        bitset<100000> dp;
        dp[0] = 1;
        sort(arr.begin(), arr.end());
        for (auto it : arr) {
            bitset<100000> valid = (dp << (100000 - it)) >> (100000 - it);
            dp |= valid << it;
        }
        for (int i = 100000; i >= 0; i--)
            if (dp[i])
                return i;
        return 0;
    }
};