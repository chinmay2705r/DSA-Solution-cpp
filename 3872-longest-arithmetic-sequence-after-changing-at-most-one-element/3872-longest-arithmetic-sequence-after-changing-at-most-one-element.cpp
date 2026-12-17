#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        // f[i] = max length of arithmetic subarray ending at i (0 changes)
        vector<int> f(n, 2);
        f[0] = 1;
        for (int i = 2; i < n; ++i) {
            if (1LL * nums[i] - nums[i - 1] == 1LL * nums[i - 1] - nums[i - 2]) {
                f[i] = f[i - 1] + 1;
            }
        }

        // g[i] = max length of arithmetic subarray starting at i (0 changes)
        vector<int> g(n, 2);
        g[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (1LL * nums[i + 1] - nums[i] == 1LL * nums[i + 2] - nums[i + 1]) {
                g[i] = g[i + 1] + 1;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max(ans, f[i]);
            ans = max(ans, g[i]);

            // Change nums[i] to extend the arithmetic subarray ending at i - 1
            if (i > 0) {
                ans = max(ans, min(n, f[i - 1] + 1));
            }

            // Change nums[i] to extend the arithmetic subarray starting at i + 1
            if (i + 1 < n) {
                ans = max(ans, min(n, g[i + 1] + 1));
            }

            // Change interior nums[i] to bridge left and right with common difference d
            if (i > 0 && i + 1 < n) {
                long long diff2 = 1LL * nums[i + 1] - nums[i - 1];
                if (diff2 % 2 == 0) {
                    long long d = diff2 / 2;
                    int len = 3;
                    if (f[i - 1] >= 2) {
                        if (1LL * nums[i - 1] - nums[i - 2] == d) {
                            len += f[i - 1] - 1;
                        }
                    }
                    if (g[i + 1] >= 2) {
                        if (1LL * nums[i + 2] - nums[i + 1] == d) {
                            len += g[i + 1] - 1;
                        }
                    }
                    ans = max(ans, len);
                }
            }
        }

        return ans;
    }
};