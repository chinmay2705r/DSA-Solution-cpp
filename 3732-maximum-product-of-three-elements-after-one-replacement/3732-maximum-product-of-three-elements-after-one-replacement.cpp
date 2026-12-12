class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = 0;
        long long max2 = 0;

        for (int x : nums) {
            long long val = llabs(static_cast<long long>(x));
            if (val > max1) {
                max2 = max1;
                max1 = val;
            } else if (val > max2) {
                max2 = val;
            }
        }

        return 100000LL * max1 * max2;
    }
};