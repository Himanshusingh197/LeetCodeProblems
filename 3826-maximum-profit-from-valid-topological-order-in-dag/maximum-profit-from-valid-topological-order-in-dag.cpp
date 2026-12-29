class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            prereq[v] |= (1 << u);
        }

        int total = 1 << n;

        vector<long long> dp(total, LLONG_MIN);

        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == LLONG_MIN)
                continue;

            int pos = __builtin_popcount((unsigned)mask) + 1;

            for (int v = 0; v < n; v++) {
                if (mask & (1 << v))
                    continue;
                if ((prereq[v] & mask) == prereq[v]) {

                    int newMask = mask | (1 << v);

                    long long profit =
                        dp[mask] + 1LL * score[v] * pos;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};
