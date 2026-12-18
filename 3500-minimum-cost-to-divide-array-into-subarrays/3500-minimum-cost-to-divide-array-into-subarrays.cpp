class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());

        vector<long long> prefNum(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        long long totalCost = prefCost[n];
        const long long INF = LLONG_MAX / 4;

        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long segCost = prefCost[i] - prefCost[j];
                long long cur = dp[j] + prefNum[i] * segCost + 1LL * k * (totalCost - prefCost[j]);
                if (cur < dp[i]) {
                    dp[i] = cur;
                }
            }
        }

        return dp[n];
    }
};