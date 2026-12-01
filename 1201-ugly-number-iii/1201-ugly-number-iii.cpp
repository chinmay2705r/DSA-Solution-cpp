
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcm(la, lb);
        long long ac = lcm(la, lc);
        long long bc = lcm(lb, lc);
        long long abc = lcm(ab, lc);

        auto count_ugly = [&](long long x) -> long long {
            return (x / la) + (x / lb) + (x / lc)
                 - (x / ab) - (x / ac) - (x / bc)
                 + (x / abc);
        };

        long long low = 1;
        long long high = min(static_cast<long long>(n) * min({la, lb, lc}), 2000000000LL);

        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (count_ugly(mid) >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(low);
    }
};