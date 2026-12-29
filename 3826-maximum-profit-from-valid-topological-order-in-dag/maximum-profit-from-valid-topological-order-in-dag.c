int maxProfit(int n, int** edges, int edgesSize, int* edgesColSize, int* score, int scoreSize) {
    int* prerequisites = calloc(n, sizeof(int));

    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        prerequisites[v] |= (1 << u);
    }

    int size = 1 << n;
    long long* dp = malloc(size * sizeof(long long));

    for (int i = 0; i < size; i++)
        dp[i] = -1;

    dp[0] = 0;

    for (int mask = 0; mask < size; mask++) {
        if (dp[mask] == -1)
            continue;

        int position = __builtin_popcount((unsigned int)mask) + 1;

        for (int node = 0; node < n; node++) {
            int bit = 1 << node;

            if (mask & bit)
                continue;

            if ((mask & prerequisites[node]) != prerequisites[node])
                continue;

            int newMask = mask | bit;
            long long newProfit = dp[mask] + 1LL * position * score[node];

            if (newProfit > dp[newMask])
                dp[newMask] = newProfit;
        }
    }

    long long ans = dp[size - 1];

    free(prerequisites);
    free(dp);

    return ans;
}