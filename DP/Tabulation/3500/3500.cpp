#include <bits/stdc++.h>
using namespace std;

class Solution 
{
public:
    /*
        題意: 可以無限拆subarray，代價是
        (nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])
        i是第i個subarray
        求最少代價

        觀察資料範圍猜可以O(n^2)，直覺上是dp + 前綴和

        先嘗試看看放參數進去
        dp[r][i] -> 前r個數字中拆i個subarray的最小代價
        這樣算下去轉移式
        算dp[r][i]的時候需要往前枚舉dp[l - 1][i - 1] -> 變成O(n ^ 3)
        會超時
        => 所以要看看i能不能省

        觀察公式: (pref_nums[r] + k * i) * sum(cost[l ... r])
        -> 拆成兩項: pref_nums[r] * sum(cost[l ... r]) | k * i * sum(cost[l ... r])

        假設S = [0 ... n - 1] -> 拆成 S1 = [0 ... a], S2 = [a + 1 ... b], S3 = [b + 1 ... n - 1]
        假設cost[0 ... a]和 = A, cost[a + 1 ... b]和=B, cost[b + 1 ... n + 1]和=C
        S1的代價變成 pref_nums[a] * A + k * 1 * A
        S2是 pref_nums[b] * B + k * 2 * B
        S3是 pref_nums[n - 1] * C + k * 3 * C
        因為pref_nums那一項與i無關，先忽略

        所以本次拆出來的代價是
        k * 1 * A + k * 2 * B + k * 3 * C = k * (1A + 2B + 3C)
        接下來要通靈
        1A + 2B + 3C 改寫成 (A + B + C) + (B + C) + C
        發現到每一項就是subarray的cost[l ... n - 1]和
        到這裡i就沒有存在的必要了
        因為我們只需要知道subarray的l跟r就可以推算答案

        至此變成dp[r] -> 前r個拆subarray的最小代價
        面對r的時候往前枚舉l
        轉移式
        dp[r] = min_{i} { dp[l - 1] + pref_nums[r] * sum(cost[l ... r]) + k * sum(cost[l ... n - 1]) }
        這樣就可以O(n ^ 2)了
    */

    inline long long getRangeSum(int l, int r, const vector<long long>& prefix)
    {
        if (l == 0)
            return prefix[r];
        return prefix[r] - prefix[l - 1];
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) 
    {
        int n = nums.size();
        vector<long long> pref_nums(n + 5, 0);
        vector<long long> pref_cost(n + 5, 0);

        pref_nums[0] = nums[0];
        pref_cost[0] = cost[0];
        for (int i = 1; i < n; ++i)
        {
            pref_nums[i] = pref_nums[i - 1] + (long long)nums[i];
            pref_cost[i] = pref_cost[i - 1] + (long long)cost[i];
        }

        vector<long long> dp(n + 5, LONG_LONG_MAX);
        for (int r = 0; r < n; ++r)
        {
            for (int l = 0; l <= r; ++l)
            {
                long long term1 = (l == 0) ? 0 : dp[l - 1];
                long long term2 = pref_nums[r] * getRangeSum(l, r, pref_cost);
                long long term3 = (long long)k * getRangeSum(l, n - 1, pref_cost);
                dp[r] = min(dp[r], term1 + term2 + term3);
            }
        }

        return dp[n - 1];
    }
};