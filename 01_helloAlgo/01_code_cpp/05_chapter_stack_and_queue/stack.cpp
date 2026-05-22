#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <stack>
using namespace std;

void printStack(stack<int> stack)
{
    bool firstElement = true;
    cout << "栈顶[";
    while (!stack.empty())
    {
        if(firstElement) {
            firstElement = false;
        }
        else {
            cout << ", ";
        }
        cout << stack.top();
        stack.pop();
    }
    cout << "]栈底" << endl;
}

int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8    
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化栈 */
    stack<int> stack;

    /* 元素入栈 */
    stack.push(1);
    stack.push(3);
    stack.push(2);
    stack.push(5);
    stack.push(4);
    cout << "栈 stack = ";
    printStack(stack);

    /* 访问栈顶元素 */
    int top = stack.top();
    cout << "栈顶元素 top = " << top << endl;

    /* 元素出栈 */
    stack.pop(); // 无返回值
    cout << "出栈元素 pop = " << top << "，出栈后 stack = ";
    printStack(stack);

    /* 获取栈的长度 */
    int size = stack.size();
    cout << "栈的长度 size = " << size << endl;

    /* 判断是否为空 */
    bool empty = stack.empty();
    cout << "栈是否为空 = " << empty << endl;

    return 0;
}