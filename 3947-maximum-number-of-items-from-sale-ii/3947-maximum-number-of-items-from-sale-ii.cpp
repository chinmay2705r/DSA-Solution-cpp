
class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        vector<int> divisible_count(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int multiple = f; multiple <= n; multiple += f) {
                divisible_count[f] += freq[multiple];
            }
        }

        vector<pair<long long, long long>> sorted_items(n);
        for (int i = 0; i < n; ++i) {
            long long f = items[i][0];
            long long p = items[i][1];
            sorted_items[i] = {p, divisible_count[f] - 1};
        }

        sort(sorted_items.begin(), sorted_items.end());

        long long rem_budget = budget;
        long long total_items = 0;
        long long min_price = sorted_items[0].first;

        for (const auto& [price, gain] : sorted_items) {
            if (price >= 2 * min_price) {
                break;
            }
            long long can_buy = min(gain, rem_budget / price);
            total_items += can_buy * 2;
            rem_budget -= can_buy * price;
        }

        total_items += rem_budget / min_price;

        return total_items;
    }
};