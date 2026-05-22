#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
using namespace std;

/* 生成一个数组，元素为 { 1, 2, ..., n }，顺序被打乱 */
vector<int> readomNumbers(int n)
{
    vector<int> nums(n);
    // 生成数组 nums = { 1, 2, 3, ..., n }
    for (int i = 0; i < n; i++)
    {
        nums[i] = i + 1;
    }
    // 使用系统时间生成随机种子
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    // 打乱数组 nums 的顺序
    shuffle(nums.begin(), nums.end(), default_random_engine(seed));
    return nums;
}

/* 查找数组 nums 中数字 1 所在索引 */
int findOne(const vector<int> &nums)
{
    for (int i = 0; i < nums.size(); i++)
    {
        // 当元素 1 在数组头部时，达到最佳时间复杂度 O(1)
        // 当元素 1 在数组尾部时，达到最差时间复杂度 O(n)
        if (nums[i] == 1)
            return i;
    }
    return -1; // 如果没有找到数字 1，返回 -1
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001);
#endif

    for (int i = 0; i < 200; i++)
    {
        int n = 100;
        vector<int> nums = readomNumbers(n);
        int index = findOne(nums);
        cout << "\n数组 [1, 2, ..., n] 被打乱后 = ";
        
        // 打印向量内容
        cout << "[ "; 
        for (const auto &num: nums) {
            if(&num != &nums[0])
            {
                cout << ", ";
            }
            cout << num;
        }
        cout << "]\n";

        cout << "数字 1 的索引为 " << index << endl;
    }

    return 0;
}