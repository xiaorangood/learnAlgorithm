#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int value;
    ListNode *next;
    ListNode(int x) : value(x), next(nullptr) {}
};

/* 基于链表实现的栈 */
class LinkedListStack
{
private:
    ListNode *stackTop; // 将头节点作为栈顶
    int stackSize;      // 栈的长度

public:
    LinkedListStack() : stackTop(nullptr), stackSize(0) {}

    ~LinkedListStack()
    {
        ListNode *temp; // 临时指针用于遍历链表
        // 遍历链表并释放所有节点的内存
        while (stackTop != nullptr)
        {
            temp = stackTop;           // 临时指针指向当前栈顶
            stackTop = stackTop->next; // 更新栈顶为下一个节点
            delete temp;               // 释放原栈顶节点的内存
        }
    }

    /* 元素入栈 */
    void push(int value)
    {
        ListNode *newNode = new ListNode(value);
        newNode->next = stackTop; // 将新节点的 next 指向当前栈顶
        stackTop = newNode;       // 更新栈顶为新节点
        stackSize++;              // 栈的长度加 1
    }

    /* 元素出栈 */
    int pop()
    {
        int value = top();         // 获取当前栈顶元素的值
        ListNode *temp = stackTop; // 临时指针指向当前栈顶
        stackTop = stackTop->next; // 更新栈顶为下一个节点
        delete temp;               // 释放原栈顶节点的内存
        stackSize--;               // 栈的长度减 1
        return value;
    }

    /* 访问栈顶元素 */
    int top()
    {
        if (isEmpty())
            throw out_of_range("栈为空");
        return stackTop->value; // 返回当前栈顶元素的值
    }

    /* 获取栈的长度 */
    int size()
    {
        return stackSize; // 返回当前栈的长度
    }

    /* 判断是否为空 */
    bool isEmpty()
    {
        return stackSize == 0; // 当栈的长度为 0 时，返回 true，否则返回 false
    }

    /* 将 List 转化为 Array 并返回 */
    vector<int> toArray()
    {
        vector<int> res(size());            // 创建一个大小为栈长度的 vector 数组
        ListNode *current = stackTop;
        for (int i = 0; i < stackSize; i++)
        {
            res[i] = current->value;
            current = current->next;
        }
        return res;
    }

};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "栈顶[";
    for (const auto &value : vec)
    {
        if(firstElement) {
            firstElement = false;
        }
        else {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]栈底" << endl;
}

/* Driver Code */
int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化栈 */
    LinkedListStack stack;

    /* 元素入栈 */
    stack.push(1);
    stack.push(3);
    stack.push(2);
    stack.push(5);
    stack.push(4);
    cout << "栈 stack = ";
    printVector(stack.toArray());

    /* 访问栈顶元素 */
    int top = stack.top();
    cout << "栈顶元素 top = " << top << endl;

    /* 元素出栈 */
    int pop = stack.pop();
    cout << "出栈元素 pop = " << pop << "，出栈后 stack = ";
    printVector(stack.toArray());

    /* 获取栈的长度 */
    int size = stack.size();
    cout << "栈的长度 size = " << size << endl;
    
    /* 判断是否为空 */
    bool empty = stack.isEmpty();
    cout << "栈是否为空 = " << empty << endl;

    return 0;
}