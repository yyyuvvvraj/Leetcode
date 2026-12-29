
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        vector<int> prereq(n, 0);

        for (auto &e : edges) {
            prereq[e[1]] |= (1 << e[0]);
        }

        int total = 1 << n;

        vector<long long> dp(total, LLONG_MIN);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == LLONG_MIN)
                continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; i++) {

                if (mask & (1 << i))
                    continue;

                if ((prereq[i] & mask) != prereq[i])
                    continue;

                int newMask = mask | (1 << i);

                long long profit =
                    dp[mask] + 1LL * pos * score[i];

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[total - 1];
    }
};

//
// Created by Yuvraj Rajni Sachin Deshmukh on 29/12/26.
//
