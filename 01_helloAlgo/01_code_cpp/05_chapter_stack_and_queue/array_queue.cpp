#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 基于数组的队列实现 */
class ArrayQueue
{
private:
    int *nums;       // 用于存储队列元素的数组
    int front;       // 队首指针，指向队首元素
    int queSize;     // 队列长度
    int queCapacity; // 队列容量
public:
    ArrayQueue(int capacity) : front(0), queSize(0), queCapacity(capacity)
    {
        nums = new int[capacity]; // 初始化数组，分配内存
    }

    ~ArrayQueue()
    {
        delete[] nums; // 释放数组内存
    }

    /* 元素入队 */
    void push(int value)
    {
        if (queSize == queCapacity)
            throw out_of_range("队列已满");
        int rear = (front + queSize) % queCapacity; // 计算队尾位置
        nums[rear] = value;                         // 将元素添加到队尾
        queSize++;                                  // 队列长度加 1
    }

    /* 元素出队 */
    int pop()
    {
        if (queSize == 0)
            throw out_of_range("队列为空");
        int num = nums[front];             // 获取队首元素的值
        front = (front + 1) % queCapacity; // 更新队首指针
        queSize--;                         // 队列长度减 1
        return num;
    }

    /* 访问队首元素 */
    int peek()
    {
        if (queSize == 0)
            throw out_of_range("队列为空");
        return nums[front]; // 返回当前队首元素的值
    }

    /* 获取队列容量 */
    int capacity()
    {
        return queCapacity; // 返回队列的容量
    }

    /* 获取队列的长度 */
    int size()
    {
        return queSize; // 返回当前队列的长度
    }

    /* 判断是否为空 */
    bool isEmpty()
    {
        return queSize == 0; // 当队列的长度为 0 时，返回 true，否则返回 false
    }

    /* 将数组转化为 Vector 并返回 */
    vector<int> toVector()
    {
        // 仅转换有效长度范围内的列表元素
        vector<int> arr(queSize);
        for (int i = 0, j = front; i < queSize; i++, j++)
        {
            arr[i] = nums[j % queCapacity];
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
    ArrayQueue *queue = new ArrayQueue(capacity);

    /* 元素入队 */
    queue->push(1);
    queue->push(3);
    queue->push(2);
    queue->push(5);
    queue->push(4);
    cout << "队列 queue = ";
    printVector(queue->toVector());

    /* 访问队首元素 */
    int peek = queue->peek();
    cout << "队首元素 peek = " << peek << endl;

    /* 元素出队 */
    peek = queue->pop();
    cout << "出队元素 pop = " << peek << "，出队后 queue = ";
    printVector(queue->toVector());

    /* 获取队列的长度 */
    int size = queue->size();
    cout << "队列长度 size = " << size << endl;

    /* 判断队列是否为空 */
    bool empty = queue->isEmpty();
    cout << "队列是否为空 = " << empty << endl;

    /* 测试环形数组 */
    for (int i = 0; i < 10; i++) {
        queue->push(i);
        queue->pop();
        cout << "第 " << i << " 轮入队 + 出队后 queue = ";
        printVector(queue->toVector());
    }

    // 释放内存
    delete queue;

    return 0;
}
