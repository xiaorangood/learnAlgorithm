#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 基于数组实现的栈 */
class ArrayStack
{
private:
    vector<int> stack; // 使用 vector 来存储栈中的元素
public:
    /* 获取栈的长度 */
    int size()
    {
        return stack.size();
    }

    /* 判断栈是否为空 */
    bool isEmpty()
    {
        return stack.size() == 0;
    }
    /* 元素入栈 */
    void push(int value)
    {
        stack.push_back(value); // 将元素添加到 vector 的末尾
    }
    /* 元素出栈 */
    int pop()
    {
        int num = top();
        stack.pop_back();
        return num;
    }
    /* 访问栈顶元素 */
    int top()
    {
        if (isEmpty())
            throw out_of_range("栈为空");
        return stack.back();
    }
    /* 返回 Vector */
    vector<int> toVector()
    {
        return stack;
    }
};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "栈顶[";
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
    ArrayStack stack;

    /* 元素入栈 */
    stack.push(1);
    stack.push(2);
    stack.push(3);
    cout << "栈 stack = ";
    printVector(stack.toVector());

    /* 访问栈顶元素 */
    cout << "栈顶元素 =" << stack.top() << endl; // 输出 3

    /* 元素出栈 */
    cout << "出栈元素 pop =" << stack.pop() << "，出栈后 stack = ";
    printVector(stack.toVector());

    /* 获取栈的长度 */
    cout << "栈的长度 size = " << stack.size() << endl;

    /* 判断是否为空 */
    cout << "栈是否为空 = " << (stack.isEmpty() ? "是" : "否") << endl; // 输出 否

    return 0;
}
