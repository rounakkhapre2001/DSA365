class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNums(n, 0);
        vector<long long> prefCost(n, 0);

        for (int i = 0; i < n; ++i) {
            prefNums[i] = nums[i] + (i > 0 ? prefNums[i - 1] : 0);
            prefCost[i] = cost[i] + (i > 0 ? prefCost[i - 1] : 0);
        }

        long long totalCost = prefCost[n - 1];
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        for (int r = 0; r < n; ++r) {
            long long suffixCost = totalCost - prefCost[r];
            for (int l = 0; l <= r; ++l) {
                long long prevCost = (l > 0) ? prefCost[l - 1] : 0;
                long long segCost = prefCost[r] - prevCost;
                long long cur = dp[l] + (prefNums[r] + k) * segCost + k * suffixCost;
                if (cur < dp[r + 1]) {
                    dp[r + 1] = cur;
                }
            }
        }

        return dp[n];
    }
};