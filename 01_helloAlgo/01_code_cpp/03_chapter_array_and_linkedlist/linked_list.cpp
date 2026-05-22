#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

/* 链表节点结构体 */
struct ListNode
{
    int val;                                   // 节点值
    ListNode *next;                            // 指向下一节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数
};

/* 打印链表 */
void printLinkedList(ListNode *head)
{
    bool firstNode = true;
    while (head != nullptr)
    {
        if (!firstNode)
        {
            cout << " -> ";
        }
        else
        {
            firstNode = false;
        }
        cout << head->val;
        head = head->next;
    }
    cout << endl;
}

/* 初始化链表 */
ListNode *initLinkedList(void)
{
    // 初始化各个节点
    ListNode *n0 = new ListNode(1);
    ListNode *n1 = new ListNode(3);
    ListNode *n2 = new ListNode(2);
    ListNode *n3 = new ListNode(5);
    ListNode *n4 = new ListNode(4);
    // 构建节点之间的引用
    n0->next = n1;
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    return n0;
}

/* 在链表的节点 n0 之后插入节点 P */
void insert(ListNode *n0, ListNode *P)
{
    ListNode *n1 = n0->next;    // 保存 n0 的下一个节点 n1
    P->next = n1;               // 将 P 的 next 指向 n1
    n0->next = P;               // 将 n0 的 next 指向 P，完成插入
}

/* 删除链表的节点 n0 之后的首个节点 */
void remove(ListNode *n0)
{
    if (n0->next == nullptr)    // 尾节点没有下一个节点，无法删除
        return;
    // n0 -> P -> n1
    ListNode *P = n0->next;     // 保存 n0 的下一个节点 P 的引用
    ListNode *n1 = P->next;     // 保存 P 的下一个节点 n1 的引用
    n0->next = n1;              // 将 n0 的 next 指向 n1，完成删除  
    // 释放内存
    delete P;                   // 删除节点 P，释放内存 
}

/* 访问链表中索引为 index 的节点 */
ListNode *access(ListNode *head, int index)
{
    for (int i = 0; i < index; i++)
    {
        if (head == nullptr)
            return nullptr;
        head = head->next;
    }
    return head;
}

/* 在链表中查找值为 target 的首个节点 */
int find(ListNode *head, int target)
{
    int index = 0;
    while (head != nullptr)
    {
        if (head->val == target)
            return index;
        head = head->next;
        index++;
    }
    return -1;
}

int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化链表 */
    ListNode *n0 = initLinkedList();
    cout << "初始化的链表为" << endl;
    printLinkedList(n0);

    /* 插入节点 */
    insert(n0, new ListNode(0));
    cout << "插入节点后的链表为" << endl;
    printLinkedList(n0);

    /* 删除节点 */
    remove(n0->next);
    cout << "删除节点后的链表为" << endl;
    printLinkedList(n0);

    /* 访问节点 */
    int index = 3;
    ListNode *node = access(n0, index);
    if (node != nullptr)
        cout << "访问索引 " << index << " 处的节点值为：" << node->val << endl;
    else
        cout << "访问索引 " << index << " 处的节点不存在。" << endl;

    /* 查找节点 */
    int target = 5;
    index = find(n0, target);
    if (index != -1)
        cout << "查找值为 " << target << " 的节点，其索引为：" << index << endl;
    else
        cout << "未找到值为 " << target << " 的节点。" << endl;

    /* 释放内存 */
    ListNode *pre;
    ListNode *cur = n0;
    while (cur != nullptr) {
        pre = cur;
        cur = cur->next;
        delete pre;
    }
    return 0;
}
