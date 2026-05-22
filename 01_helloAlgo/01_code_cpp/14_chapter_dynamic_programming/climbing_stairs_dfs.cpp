#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 搜索 */
int dfs(int i) {
    // 已知 dp[1] 和 dp[2] ，返回之
    if (i == 1 || i == 2)
        return i;
    // dp[i] = dp[i-1] + dp[i-2]
    int count = dfs(i - 1) + dfs(i - 2);
    return count;
}

/* 爬楼梯：搜索 */
int climbingStairsDFS(int n) {
    return dfs(n);
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = 9;

    int res = climbingStairsDFS(n);
    cout << "爬 " << n << " 阶楼梯共有 " << res << " 种方案" << endl;

    return 0;
}
