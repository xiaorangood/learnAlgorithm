#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

void printVector(const vector<int> &nums)
{
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i];
        if (i != nums.size() - 1)
            cout << ", ";
    }
    cout << "]" << endl;
}

/* 方法一：暴力枚举 */
vector<int> twoSumBruteForce(vector<int> &nums, int target)
{
    int size = nums.size();
    // 两层循环，时间复杂度为 O(n^2)
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (nums[i] + nums[j] == target)
                return {i, j};
        }
    }
    return {};
}

/* 方法二：辅助哈希表 */
vector<int> twoSumHashTable(vector<int> &nums, int target)
{
    int size = nums.size();
    // 辅助哈希表，空间复杂度为 O(n)
    unordered_map<int, int> dic;
    // 单层循环，时间复杂度为 O(n)
    for (int i = 0; i < size; i++)
    {
        if (dic.find(target - nums[i]) != dic.end())
        {
            return {dic[target - nums[i]], i};
        }
        dic.emplace(nums[i], i);
    }
    return {};
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    // ======= Test Case =======
    vector<int> nums = {2, 7, 11, 15};
    int target = 13;

    // ====== Driver Code ======
    // 方法一
    vector<int> res = twoSumBruteForce(nums, target);
    cout << "方法一 res = ";
    printVector(res);
    // 方法二
    res = twoSumHashTable(nums, target);
    cout << "方法二 res = ";
    printVector(res);

    return 0;
}
