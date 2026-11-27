class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> val(n);

        for (int i = 0; i < n; i++) {
            val[i] = 1;

            for (int j = 0; j < n; j++) {
                if (i != j && items[j][0] % items[i][0] == 0) {
                    val[i]++;
                }
            }
        }

        vector<array<int, 2>> a;

        for (int i = 0; i < n; i++) {
            a.push_back({items[i][1], val[i]});
        }

        sort(a.rbegin(), a.rend());

        const int NEG = -1000000000;

        vector<int> dp(budget + 1, NEG);
        dp[0] = 0;

        int ans = 0;
        int i = 0;

        while (i < n) {
            int price = a[i][0];

            vector<int> req(budget + 1, NEG);

            int j = i;

            while (j < n && a[j][0] == price) {
                int w = a[j][0];
                int v = a[j][1];

                for (int c = budget; c >= w; c--) {
                    if (dp[c - w] != NEG) {
                        req[c] = max(req[c], dp[c - w] + v);
                        dp[c] = max(dp[c], dp[c - w] + v);
                    }
                }

                j++;
            }

            for (int c = 0; c <= budget; c++) {
                if (req[c] != NEG) {
                    ans = max(ans, req[c] + (budget - c) / price);
                }
            }

            i = j;
        }

        return ans;
    }
};