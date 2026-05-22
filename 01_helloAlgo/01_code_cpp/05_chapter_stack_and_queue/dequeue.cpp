#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <deque>
using namespace std;

void printDeque(deque<int> &deq) {
    cout << "队首[";
    for (size_t i = 0; i < deq.size(); i++) {
        cout << deq[i];
        if (i != deq.size() - 1) {
            cout << ", ";
        }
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

    /* 创建一个双端队列 */
    deque<int> deq;

    /* 元素入队 */
    deq.push_back(1); // 从队尾入队
    deq.push_back(3);
    deq.push_back(2);
    deq.push_back(5);
    deq.push_back(4);
    cout << "双端队列 deq = [";
    printDeque(deq);

    cout << "]" << endl;
    /* 访问队首元素 */
    int front = deq.front();
    cout << "队首元素 front = " << front << endl;
    /* 访问队尾元素 */
    int back = deq.back();
    cout << "队尾元素 back = " << back << endl;

    /* 从队首出队 */
    deq.pop_front();
    cout << "队首出队元素 popFront = " << front << "，队首出队后 deque = ";
    printDeque(deq);
    /* 从队尾出队 */
    deq.pop_back();
    cout << "队尾出队元素 popBack = " << back << "，队尾出队后 deque = ";
    printDeque(deq);

    /* 获取双向队列的长度 */
    int size = deq.size();
    cout << "双向队列长度 size = " << size << endl;

    /* 判断双向队列是否为空 */
    bool empty = deq.empty();
    cout << "双向队列是否为空 = " << empty << endl;

    return 0;
}
