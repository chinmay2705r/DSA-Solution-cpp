class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long total_sum = 0;
        for (int x : nums) {
            total_sum += x;
        }

        long long left_sum = 0;
        long long min_diff = LLONG_MAX;
        int best_idx = 0;

        for (int i = 0; i < n; ++i) {
            left_sum += nums[i];
            long long left_avg = left_sum / (i + 1);

            long long right_avg = 0;
            int right_count = n - i - 1;
            if (right_count > 0) {
                right_avg = (total_sum - left_sum) / right_count;
            }

            long long diff = llabs(left_avg - right_avg);
            if (diff < min_diff) {
                min_diff = diff;
                best_idx = i;
                if (min_diff == 0) {
                    return best_idx;
                }
            }
        }

        return best_idx;
    }
};