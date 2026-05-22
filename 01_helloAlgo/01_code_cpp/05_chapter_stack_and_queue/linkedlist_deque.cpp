#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 双向链表节点 */
struct DoublyListNode
{
    int val;              // 节点值
    DoublyListNode *next; // 后继节点指针
    DoublyListNode *prev; // 前驱节点指针
    DoublyListNode(int val) : val(val), prev(nullptr), next(nullptr) {}
};

/* 基于链表实现的双向队列 */
class LinkedListDequeue
{
private:
    DoublyListNode *front, *rear; // 头节点 front ，尾节点 rear
    int queSize = 0;              // 双向队列的长度

public:
    /* 构造方法 */
    LinkedListDequeue() : front(nullptr), rear(nullptr) {};
    /* 析构方法 */
    ~LinkedListDequeue()
    {
        // 遍历链表删除节点，释放内存
        DoublyListNode *pre, *cur = front;
        while (cur != nullptr)
        {
            pre = cur;
            cur = cur->next;
            delete pre;
        }
    }

    /* 获取双向队列的长度 */
    int size()
    {
        return queSize;
    }

    /* 判断双向队列是否为空 */
    bool isEmpty()
    {
        return size() == 0;
    }

    /* 队首入队 */
    void pushFront(int num)
    {
        DoublyListNode *node = new DoublyListNode(num);
        if (isEmpty())
        {
            front = rear = node;
        }
        else
        {
            node->next = front; // 新节点指向原队首节点
            front->prev = node; // 原队首节点指向新节点
            front = node;       // 更新队首指针，指向新节点
        }
        queSize++;
    }

    /* 队尾入队 */
    void pushBack(int num)
    {
        DoublyListNode *node = new DoublyListNode(num);
        if (isEmpty())
        {
            front = rear = node;
        }
        else
        {
            rear->next = node; // 原队尾节点指向新节点
            node->prev = rear; // 新节点指向原队尾节点
            rear = node;       // 更新队尾指针，指向新节点
        }
        queSize++;
    }

    /* 队首出队 */
    int popFront()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        int num = front->val;                    // 获取队首元素
        DoublyListNode *frontNext = front->next; // 获取队首节点的后继节点
        if (frontNext != nullptr)
        {
            frontNext->prev = nullptr; // 后继节点的前驱指针置空
            front->next = nullptr;     // 原队首节点的后继指针置空
        }
        delete front;      // 删除原队首节点，释放内存
        front = frontNext; // 更新队首指针，指向后继节点
        queSize--;         // 更新双向队列长度
        return num;        // 返回出队的元素
    }

    /* 队尾出队 */
    int popBack()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        int num = rear->val;                   // 获取队尾元素
        DoublyListNode *rearPrev = rear->prev; // 获取队尾节点的前驱节点
        if (rearPrev != nullptr)
        {
            rearPrev->next = nullptr; // 前驱节点的后继指针置空
            rear->prev = nullptr;     // 原队尾节点的前驱指针置空
        }
        delete rear;     // 删除原队尾节点，释放内存
        rear = rearPrev; // 更新队尾指针，指向前驱节点
        queSize--;       // 更新双向队列长度
        return num;      // 返回出队的元素
    }

    /* 访问队首元素 */
    int peekFront()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        return front->val;
    }

    /* 访问队尾元素 */
    int peekBack()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        return rear->val;
    }

    /* 返回数组用于打印 */
    vector<int> toVector()
    {
        DoublyListNode *node = front;
        vector<int> res(size());
        for (int i = 0; i < res.size(); i++)
        {
            res[i] = node->val;
            node = node->next;
        }
        return res;
    }
};

/* 打印 Vector */
void printVector(const vector<int> &vec)
{
    cout << "队首[";
    for (int i = 0; i < vec.size(); i++)
    {
        cout << vec[i];
        if (i < vec.size() - 1)
        {
            cout << ", ";
        }
    }
    cout << "] 队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化双向队列 */
    LinkedListDequeue *deque = new LinkedListDequeue();
    deque->pushBack(3);
    deque->pushBack(2);
    deque->pushBack(5);
    cout << "双向队列 deque = ";
    printVector(deque->toVector());

    /* 访问元素 */
    int peekFirst = deque->peekFront();
    cout << "队首元素 peekFirst = " << peekFirst << endl;
    int peekLast = deque->peekBack();
    cout << "队尾元素 peekLast = " << peekLast << endl;

    /* 元素入队 */
    deque->pushBack(4);
    cout << "元素 4 队尾入队后 deque =";
    printVector(deque->toVector());
    deque->pushFront(1);
    cout << "元素 1 队首入队后 deque = ";
    printVector(deque->toVector());

    /* 元素出队 */
    int popLast = deque->popBack();
    cout << "队尾出队元素 = " << popLast << "，队尾出队后 deque = ";
    printVector(deque->toVector());
    int popFirst = deque->popFront();
    cout << "队首出队元素 = " << popFirst << "，队首出队后 deque = ";
    printVector(deque->toVector());

    /* 获取双向队列的长度 */
    int size = deque->size();
    cout << "双向队列长度 size = " << size << endl;

    /* 判断双向队列是否为空 */
    bool isEmpty = deque->isEmpty();
    cout << "双向队列是否为空 = " << boolalpha << isEmpty << endl;

    // 释放内存
    delete deque;

    return 0;
}
