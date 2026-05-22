#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int value;      // 节点的值
    ListNode *next; // 指向下一个节点的指针

    ListNode(int val) : value(val), next(nullptr) {} // 构造函数，初始化节点值和指针
};

/* 基于链表的队列实现 */
class LinkedListQueue
{
private:
    ListNode *front; // 列表头节点作为队头指针
    ListNode *rear;  // 列表尾节点作为队尾指针
    int queueSize;   // 队列的长度

public:
    LinkedListQueue() : front(nullptr), rear(nullptr), queueSize(0) {} // 构造函数，初始化队列为空
    ~LinkedListQueue()                                                 // 析构函数，释放队列中的所有节点
    {
        while (front != nullptr)
        {
            ListNode *temp = front;
            front = front->next;
            delete temp;
        }
    }

    /* 获取队列的长度 */
    int size() const
    {
        return queueSize;
    }

    /* 判断队列是否为空 */
    bool isEmpty() const
    {
        return queueSize == 0;
    }

    /* 元素入队 */
    void push(int value)
    {
        ListNode *newNode = new ListNode(value); // 创建一个新的节点
        // 如果队列为空，则令头、尾节点都指向该节点
        if (nullptr == front || nullptr == rear)
        {
            front = rear = newNode;
        }
        else // 如果队列不为空，则将该节点添加到尾节点后
        {
            rear->next = newNode; // 将新节点链接到队尾
            rear = newNode;       // 更新 rear 指针
        }
        queueSize++; // 增加队列长度
    }

    /* 出队 */
    int pop()
    {
        int num = peek();
        // 删除头节点
        ListNode *tmp = front;
        front = front->next;
        // 释放内存
        delete tmp;
        queueSize--;
        return num;
    }

    /* 访问队首元素 */
    int peek()
    {
        if (size() == 0)
            throw out_of_range("队列为空");
        return front->value;
    }

    /* 将链表转化为 Vector 并返回 */
    vector<int> toVector()
    {
        ListNode *node = front;
        vector<int> res(size());
        for (int i = 0; i < res.size(); i++)
        {
            res[i] = node->value;
            node = node->next;
        }
        return res;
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
    LinkedListQueue queue;
    /* 元素入队 */
    queue.push(1);
    queue.push(3);
    queue.push(2);
    queue.push(5);
    queue.push(4);
    cout << "队列 queue = ";
    printVector(queue.toVector());

    /* 访问队首元素 */
    int peek = queue.peek();
    cout << "队首元素 = " << peek << endl;

    /* 元素出队 */
    peek = queue.pop();
    cout << "出队元素 pop = " << peek << "，出队后 queue = ";
    printVector(queue.toVector());

    /* 获取队列的长度 */
    cout << "队列长度 size = " << queue.size() << endl;

    /* 判断队列是否为空 */
    cout << "队列是否为空 empty = " << (queue.isEmpty() ? "是" : "否") << endl;

    return 0;
}
