#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <sstream>
using namespace std;

/* for 循环 */
int forloop(int n)
{
    int res = 0;
    // 循环求和 1, 2, 3, ..., n
    for (int i = 1; i <= n; i++)
    {
        res += i;
    }
    return res;
}

/* while 循环 */
int whileloop(int n)
{
    int res = 0;
    int i = 1;      // 初始化条件变量
    // 循环求和 1, 2, 3, ..., n
    while (i <= n)
    {
        res += i;
        i++;        // 更新条件变量
    }
    return res;
}

/* while 循环（更新两次）*/
int whileloop_twice(int n)
{
    int res = 0;
    int i = 1;      // 初始化条件变量
    // 循环求和 1, 4, 10, ...
    while (i <= n)
    {
        res += i;
        // 更新条件变量
        i++;    
        i *= 2;    
    }
    return res;
}

/* 双层 for 循环 */
string nestedForLoop(int n)
{
    ostringstream res;
    // 循环 i = 1, 2, ..., n-1, n
    for (int i = 1; i <= n; ++i)
    {
        res << "    ";
        // 循环 j = 1, 2, ..., n-1, n
        for (int j = 1; j <= n; ++j)
        {
            res << "(" << i << ", " << j << "), ";
        }
        res << "\n";
    }
    return res.str();
}

/* Driver code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001); 
#endif
    int n = 10;
    int res = 0;

    res = forloop(n);
    cout << "\nfor 循环的求和结果 res = " << res << endl;

    res = whileloop(n);
    cout << "\nwhile 循环的求和结果 res = " << res << endl;

    res = whileloop_twice(n);
    cout << "\nwhile 循环（更新两次）的求和结果 res = " << res << endl;

    string nestedRes = nestedForLoop(4);
    cout << "\n双层 for 循环的结果 nestedRes = \n" << nestedRes << endl;

    return 0;
}