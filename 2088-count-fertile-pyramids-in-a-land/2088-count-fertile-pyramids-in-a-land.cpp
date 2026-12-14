class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());

        vector<vector<int>> dp(m, vector<int>(n, 0));
        int ans = 0;

        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    dp[r][c] = 0;
                } else if (r + 1 == m) {
                    dp[r][c] = 1;
                } else {
                    int left = (c > 0) ? dp[r + 1][c - 1] : 0;
                    int mid = dp[r + 1][c];
                    int right = (c + 1 < n) ? dp[r + 1][c + 1] : 0;
                    dp[r][c] = 1 + min({left, mid, right});
                }

                if (dp[r][c] > 1) {
                    ans += dp[r][c] - 1;
                }
            }
        }
        vector<vector<int>> inv_dp(m, vector<int>(n, 0));

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    inv_dp[r][c] = 0;
                } else if (r == 0) {
                    inv_dp[r][c] = 1;
                } else {
                    int left = (c > 0) ? inv_dp[r - 1][c - 1] : 0;
                    int mid = inv_dp[r - 1][c];
                    int right = (c + 1 < n) ? inv_dp[r - 1][c + 1] : 0;
                    inv_dp[r][c] = 1 + min({left, mid, right});
                }

                if (inv_dp[r][c] > 1) {
                    ans += inv_dp[r][c] - 1;
                }
            }
        }

        return ans;
    }
};