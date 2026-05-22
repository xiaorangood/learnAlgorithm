#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <queue>
using namespace std;

void printQueue(queue<int> q) {
    cout << "队头[";
    while (!q.empty()) {
        cout << q.front();
        q.pop();
        if (!q.empty()) {
            cout << ", ";
        }
    }
    cout << "]队尾" << endl;
}

/* Driver Code */
int main(void)
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 创建一个队列 */
    queue<int> queue;

    /* 元素入队 */
    queue.push(1);
    queue.push(3);
    queue.push(2);
    queue.push(5);
    queue.push(4);
    cout << "队列 queue = ";
    printQueue(queue);

    /* 访问队首元素 */
    int front = queue.front();
    cout << "队首元素 front = " << front << endl;

    /* 元素出队 */
    queue.pop();
    /* 元素出队 */
    queue.pop();
    cout << "出队元素 front = " << front << "，出队后 queue = ";
    printQueue(queue);

    /* 获取队列的长度 */
    cout << "队列长度 size = " << queue.size() << endl;

    /* 判断队列是否为空 */
    cout << "队列是否为空 empty = " << (queue.empty() ? "是" : "否") << endl;
    return 0;
}
