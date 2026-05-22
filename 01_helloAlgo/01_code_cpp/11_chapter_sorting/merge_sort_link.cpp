#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class LinkedListMergeSort
{
public:
    // 获取链表长度
    static int getLength(ListNode *head)
    {
        int length = 0;
        while (head)
        {
            length++;
            head = head->next;
        }
        return length;
    }

    // 分割链表：从head开始，取前n个节点，返回剩余部分的头节点
    static ListNode *split(ListNode *head, int n)
    {
        while (--n && head)
        {
            head = head->next;
        }
        if (!head)
            return nullptr;

        ListNode *rest = head->next;
        head->next = nullptr; // 切断链表
        return rest;
    }

    // 合并两个有序链表
    static ListNode *merge(ListNode *l1, ListNode *l2)
    {
        ListNode dummy(0);
        ListNode *tail = &dummy;

        while (l1 && l2)
        {
            if (l1->val <= l2->val)
            {
                tail->next = l1;
                l1 = l1->next;
            }
            else
            {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next; // 更新尾节点
        }

        tail->next = l1 ? l1 : l2; // 左右部分中，剩下的节点
        return dummy.next;
    }

    // 自底向上归并排序（O(1)空间）
    static ListNode *sortList(ListNode *head)
    {
        if (!head || !head->next)
            return head;

        int length = getLength(head);
        ListNode dummy(0);
        dummy.next = head;

        // 步长从1开始，每次翻倍
        for (int step = 1; step < length; step *= 2)
        {
            ListNode *cur = dummy.next; // 当前处理的节点，从第一个节点开始
            ListNode *tail = &dummy;    // 已排序部分的尾节点

            while (cur)
            {
                // 获取第一个子链表
                ListNode *left = cur;
                ListNode *right = split(left, step); // 分割出左子链表
                cur = split(right, step);            // 分割出右子链表，cur指向剩余部分

                // 合并两个子链表
                ListNode *merged = merge(left, right);

                // 连接到已排序部分
                tail->next = merged;

                // 移动tail到合并后链表的末尾
                while (tail->next)
                {
                    tail = tail->next;
                }
            }
        }

        return dummy.next;
    }
};

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 归并排序 */
    ListNode *head = new ListNode(3);
    head->next = new ListNode(2);
    head->next->next = new ListNode(6);
    head->next->next->next = new ListNode(0);
    head->next->next->next->next = new ListNode(1);
    head->next->next->next->next->next = new ListNode(5);
    head->next->next->next->next->next->next = new ListNode(4);
    cout << "归并排序前链表 = ";
    ListNode *cur = head;
    while (cur)
    {
        cout << cur->val << ", ";
        cur = cur->next;
    }
    cout << "\b\b " << endl;

    head = LinkedListMergeSort::sortList(head);
    cout << "归并排序后链表 = ";
    cur = head;
    while (cur)
    {
        cout << cur->val << ", ";
        cur = cur->next;
    }
    cout << "\b\b " << endl;

    while (head)
    {
        cur = head;
        head = head->next;
        delete cur;
    }

    return 0;
}
