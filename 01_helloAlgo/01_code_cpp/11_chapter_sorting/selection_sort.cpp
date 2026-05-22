#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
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

/* 选择排序 */
void selectionSort(vector<int> &nums)
{
    int n = nums.size();
    // 外循环：未排序区间为 [i, n-1]
    for (int i = 0; i < n - 1; i++)
    {
        // 内循环：找到未排序区间内的最小元素
        int k = i;
        for (int j = i + 1; j < n; j++)
        {
            if (nums[j] < nums[k])
                k = j; // 记录最小元素的索引
        }
        // 将该最小元素与未排序区间的首个元素交换
        swap(nums[i], nums[k]);
    }
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    vector<int> nums = {4, 1, 3, 1, 5, 2};
    selectionSort(nums);

    cout << "选择排序完成后 nums = ";
    printVector(nums);

    return 0;
}
