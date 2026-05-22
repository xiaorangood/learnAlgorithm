#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 零钱兑换 II：动态规划 */
int coinChangeIIDP(vector<int> &coins, int amt)
{
    int n = coins.size();
    // 初始化 dp 表
    vector<vector<int>> dp(n + 1, vector<int>(amt + 1, 0));
    // 初始化首列
    for (int i = 0; i <= n; i++)
    {
        dp[i][0] = 1;
    }
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int a = 1; a <= amt; a++)
        {
            if (coins[i - 1] > a)
            {
                // 若超过目标金额，则不选硬币 i
                dp[i][a] = dp[i - 1][a];
            }
            else
            {
                // 不选和选硬币 i 这两种方案之和
                dp[i][a] = dp[i - 1][a] + dp[i][a - coins[i - 1]];
            }
        }
    }
    return dp[n][amt];
}

/* 零钱兑换 II：空间优化后的动态规划 */
int coinChangeIIDPComp(vector<int> &coins, int amt)
{
    int n = coins.size();
    // 初始化 dp 表
    vector<int> dp(amt + 1, 0);
    dp[0] = 1;
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int a = 1; a <= amt; a++)
        {
            if (coins[i - 1] > a)
            {
                // 若超过目标金额，则不选硬币 i
                dp[a] = dp[a];
            }
            else
            {
                // 不选和选硬币 i 这两种方案之和
                dp[a] = dp[a] + dp[a - coins[i - 1]];
            }
        }
    }
    return dp[amt];
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    vector<int> coins = {1, 2, 5};
    int amt = 5;

    // 动态规划
    int res = coinChangeIIDP(coins, amt);
    cout << "凑出目标金额的硬币组合数量为 " << res << endl;

    // 空间优化后的动态规划
    res = coinChangeIIDPComp(coins, amt);
    cout << "凑出目标金额的硬币组合数量为 " << res << endl;

    return 0;
}
