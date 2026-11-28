
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        // Step 1: Find frequency of every factor
        vector<int> freq(n + 1, 0);

        int minPrice = INT_MAX;

        for (auto &it : items) {
            int factor = it[0];
            int price = it[1];

            freq[factor]++;

            minPrice = min(minPrice, price);
        }

        // Step 2: Calculate gain for every factor
        vector<int> gain(n + 1, 0);

        for (int i = 1; i <= n; i++) {

            for (int j = i; j <= n; j += i) {
                gain[i] += freq[j];
            }

            // Cannot receive a free copy of itself
            gain[i]--;
        }

        // Step 3: Store useful boosted purchases
        vector<pair<int, int>> deals;

        for (auto &it : items) {

            int factor = it[0];
            int price = it[1];

            if (gain[factor] > 0 &&
                price < 2LL * minPrice) {

                deals.push_back({price, gain[factor]});
            }
        }

        // Step 4: Sort by increasing price
        sort(deals.begin(), deals.end());

        long long ans = 0;
        long long remaining = budget;

        // Step 5: Buy boosted copies first
        for (auto &deal : deals) {

            long long price = deal.first;
            long long count = deal.second;

            long long buy = min(count, remaining / price);

            ans += 2LL * buy;

            remaining -= buy * price;
        }

        // Step 6: Spend remaining budget on cheapest item
        ans += remaining / minPrice;

        return (int)ans;
    }
};
