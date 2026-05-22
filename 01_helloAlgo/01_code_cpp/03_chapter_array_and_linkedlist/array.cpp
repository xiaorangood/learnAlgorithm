#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
using namespace std;

/* 打印数组 */
template <typename T>
void printArray(T *arr, int n)
{
    cout << "[";
    for (int i = 0; i < n - 1; i++)
    {
        cout << arr[i] << ", ";
    }
    if (n >= 1)
        cout << arr[n - 1] << "]" << endl;
    else
        cout << "]" << endl;
}

void initArray(void)
{
    /* 初始化数组 */
    // 存储在栈上
    int arr1[5];
    int nums1[5] = {1, 3, 2, 5, 4};

    // 存储在堆上（需要手动释放空间）
    int *arr2 = new int[5];
    int *nums2 = new int[5]{1, 3, 2, 5, 4};

    // 动态分配数组（需要手动释放空间）
    int size = 5;
    int *arr3 = new int[size];
    int *nums3 = new int[size]{1, 3, 2, 5, 4};

    cout << "初始化存储在栈上的数组：" << endl;
    printArray(arr1, 5);
    printArray(nums1, 5);
    cout << "初始化存储在堆上的数组：" << endl;
    printArray(arr2, 5);
    printArray(nums2, 5);
    cout << "初始化存储在堆上的动态数组：" << endl;
    printArray(nums3, size);

    /* 删除存储在堆上的数组 */
    delete[] arr2; // 删除数组
    delete[] nums2;
    delete[] arr3;
    delete[] nums3;
    arr2 = nullptr; // 可选：将指针设为空指针，避免悬空指针
    nums2 = nullptr;
    arr3 = nullptr;
    nums3 = nullptr;
}

/* 随机访问元素 */
int randomAccess(int *nums, int size)
{
    // 在区间 [0, size) 中随机抽取一个数字
    int randomIndex = rand() % size;
    // 获取并返回随机元素
    int randomNum = nums[randomIndex];
    return randomNum;
}

/* 在数组的索引 index 处插入元素 num */
void insert(int *nums, int size, int num, int index)
{
    // 把索引 index 以及之后的所有元素向后移动一位
    for (int i = size - 1; i > index; i--)
    {
        nums[i] = nums[i - 1];
    }
    // 将 num 赋给 index 处的元素
    nums[index] = num;
}

/* 扩展数组长度 */
int *extend(int *nums, int size, int enlarge)
{
    // 初始化一个扩展长度后的数组
    int *res = new int[size + enlarge];
    // 将原数组中的所有元素复制到新数组
    for (int i = 0; i < size; i++)
    {
        res[i] = nums[i];
    }
    // 释放内存
    delete[] nums;
    // 返回扩展后的新数组
    return res;
}

/* 删除索引 index 处的元素 */
void remove(int *nums, int size, int index)
{
    // 把索引 index 之后的所有元素向前移动一位
    for (int i = index; i < size - 1; i++)
    {
        nums[i] = nums[i + 1];
    }
}

/* 遍历数组 */
int traverse(int *nums, int size)
{
    int count = 0;
    // 通过索引遍历数组
    for (int i = 0; i < size; i++)
    {
        count += nums[i];
    }
    return count;
}

/* 在数组中查找指定元素 */
int find(int *nums, int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (nums[i] == target)
            return i;
    }
    return -1;
}

/* Driver Code */
int main(void)
{
#ifdef __WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleOutputCP(165001);
#endif
    /* 初始化数组 */
    initArray();
    int size = 5;
    int *nums = new int[size]{1, 2, 3, 4, 5};
    cout << "在 nums 中所有元素：";
    printArray(nums, size);

    /* 随机访问 */
    int randomNum = randomAccess(nums, size);
    cout << "在 nums 中获取随机元素：" << randomNum << endl;

    /* 插入元素 */
    insert(nums, size, 6, 2); // 在索引 2 处插入元素 6，最后一个元素 5 “丢失”
    cout << "在 nums 中索引 2 处插入元素 6 后，所有元素：";
    printArray(nums, size);

    /* 长度扩展 */
    int enlarge = 1;
    nums = extend(nums, size, enlarge);
    size += enlarge;
    cout << "在 nums 中扩展长度后，所有元素：";
    printArray(nums, size);

    /* 插入元素 */
    insert(nums, size, 7, 0); // 在索引 0 处插入元素 7，最后一个元素 5 “丢失”
    cout << "在 nums 中索引 0 处插入元素 7 后，所有元素：";
    printArray(nums, size);

    /* 删除元素 */
    remove(nums, size, 1); // 删除索引 1 处的元素，最后元素重复为 4
    cout << "在 nums 中删除索引 1 处的元素后，所有元素：";
    printArray(nums, size);

    /* 遍历数组 */
    cout << "通过索引遍历所有元素的和：" << traverse(nums, size) << endl;

    /* 查找元素 */
    int index = find(nums, size, 3);
    cout << "在 nums 中查找元素 3 ，得到索引 = " << index << endl;

    // 释放内存
    delete[] nums;

    return 0;
}