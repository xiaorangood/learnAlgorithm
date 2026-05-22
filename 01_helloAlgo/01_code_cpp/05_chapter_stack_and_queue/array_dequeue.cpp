#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 基于环形数组实现的双向队列 */
class ArrayDequeue
{
private:
    vector<int> nums; // 用于存储双向队列元素的数组
    int front;        // 队首指针，指向双向队首元素
    int queSize;      // 双向队列长度

public:
    ArrayDequeue(int capacity) : front(0), queSize(0)
    {
        nums.resize(capacity); // 初始化数组大小为 capacity
    }

    ~ArrayDequeue()
    {
        // vector 会自动管理内存，无需手动释放
    }

    /* 获取双向队列的容量 */
    int capacity()
    {
        return nums.size();
    }

    /* 获取双向队列的长度 */
    int size()
    {
        return queSize;
    }

    /* 判断双向队列是否为空 */
    bool isEmpty()
    {
        return queSize == 0;
    }

    /* 计算环形数组索引 */
    int index(int i)
    {
        // 通过取余操作实现数组首尾相连
        // 当 i 越过数组尾部后，回到头部
        // 当 i 越过数组头部后，回到尾部
        return (capacity() + i) % capacity();
    }

    /* 队首入队 */
    void pushFront(int num)
    {
        if (queSize == capacity())
        {
            throw runtime_error("队列已满，无法入队");
        }
        front = index(front - 1); // 更新队首指针，向前移动一位
        nums[front] = num;        // 在新的队首位置插入元素
        queSize++;                // 更新双向队列长度
    }

    /* 队尾入队 */
    void pushBack(int num)
    {
        if (queSize == capacity())
        {
            throw runtime_error("队列已满，无法入队");
        }
        // 计算队尾位置的索引，队尾位置在队首指针后 queSize 个位置
        int rearIndex = index(front + queSize);
        // 将 num 添加至队尾
        nums[rearIndex] = num; // 在队尾位置插入元素
        queSize++;             // 更新双向队列长度
    }

    /* 队首出队 */
    int popFront()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        int num = nums[front];    // 获取队首元素
        front = index(front + 1); // 更新队首指针，向后移动一位
        queSize--;                // 更新双向队列长度
        return num;               // 返回出队的元素
    }

    /* 队尾出队 */
    int popBack()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        // 计算队尾位置的索引
        int rearIndex = index(front + queSize - 1);
        int num = nums[rearIndex]; // 获取队尾元素
        queSize--;                 // 更新双向队列长度
        return num;                // 返回出队的元素
    }

    /* 访问队首元素 */
    int peekFront()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        return nums[front];
    }

    /* 访问队尾元素 */
    int peekBack()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        // 计算尾元素索引
        int last = index(front + queSize - 1);
        return nums[last];
    }

    /* 将数组转化为 Vector 并返回 */
    vector<int> toVector()
    {
        // 仅转换有效长度范围内的列表元素
        vector<int> arr(queSize);
        for (int i = 0, j = front; i < queSize; i++, j++)
        {
            arr[i] = nums[index(j)]; // 通过 index 函数计算环形数组索引
        }
        return arr;
    }
};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "队首[";
    for (const auto &value : vec)
    {
        if (firstElement)
        {
            firstElement = false;
        }
        else
        {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化队列 */
    int capacity = 10;
    ArrayDequeue *deque = new ArrayDequeue(capacity);
    deque->pushBack(3);
    deque->pushBack(2);
    deque->pushBack(5);
    cout << "双向队列 deque = ";
    printVector(deque->toVector());

    /* 访问元素 */
    int peekFront = deque->peekFront();
    cout << "队首元素 peekFront = " << peekFront << endl;
    int peekBack = deque->peekBack();
    cout << "队尾元素 peekBack = " << peekBack << endl;

    /* 队首入队 */
    deque->pushBack(4);
    cout << "元素 4 队尾入队后 deque = ";
    printVector(deque->toVector());
    deque->pushFront(1);
    cout << "元素 1 队首入队后 deque = ";
    printVector(deque->toVector());

    /* 元素出队 */
    int popBack = deque->popBack();
    cout << "队尾出队元素 = " << popBack << "，队尾出队后 deque = ";
    printVector(deque->toVector());
    int popFront = deque->popFront();
    cout << "队首出队元素 = " << popFront << "，队首出队后 deque = ";
    printVector(deque->toVector());

    /* 获取队列的长度 */
    int size = deque->size();
    cout << "双向队列长度 size = " << size << endl;

    /* 判断队列是否为空 */
    bool empty = deque->isEmpty();
    cout << "双向队列是否为空 = " << empty << endl;

    // 释放内存
    delete deque;

    return 0;
}
