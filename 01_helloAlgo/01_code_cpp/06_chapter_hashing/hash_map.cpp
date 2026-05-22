#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <unordered_map>
using namespace std;

void printHashMap(unordered_map<int, string> map)
{
    for (auto kv : map)
    {
        cout << "    " << kv.first << " -> " << kv.second << '\n';
    }
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化哈希表 */
    unordered_map<int, string> map;

    /* 添加操作 */
    // 在哈希表中添加键值对 (key, value)
    map[12836] = "小哈";
    map[15937] = "小啰";
    map[16750] = "小算";
    map[13276] = "小法";
    map[10583] = "小鸭";
    cout << "\n添加完成后，哈希表为\n    Key -> Value" << endl;
    printHashMap(map);

    /* 查询操作 */
    // 向哈希表中输入键 key ，得到值 value
    string name = map[15937];
    cout << "\n输入学号 15937 ，查询到姓名 " << name << endl;

    /* 删除操作 */
    // 在哈希表中删除键值对 (key, value)
    map.erase(10583);
    cout << "\n删除 10583 后，哈希表为\n    Key -> Value" << endl;
    printHashMap(map);

    /* 遍历哈希表 */
    // 遍历键值对 Key->Value
    cout << "\n遍历键值对 Key->Value" << endl;
    for (auto kv : map)
    {
        cout << "    " << kv.first << " -> " << kv.second << endl;
    }
    cout << "\n使用迭代器遍历 Key->Value" << endl;
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        cout << "    " << iter->first << "->" << iter->second << endl;
    }
    cout << "\n使用结构化绑定遍历 Key->Value" << endl;
    for (auto &[key, value] : map)
    {
        cout << "    " << key << "->" << value << endl;
    }
    // 遍历键 Key
    cout << "\n遍历键Key: ";
    for (auto kv : map)
    {
        cout << kv.first << " ";
    }
    cout << "\n使用迭代器遍历 Key: ";
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        cout << iter->first << " " ;
    }
    cout << "\n使用结构化绑定遍历 Key: ";
    for (auto &[key, _] : map)
    {
        cout << key << " ";
    }
    cout << endl;

    // 遍历值 value
    cout << "\n遍历值 Value: ";
    for (auto kv : map)
    {
        cout << kv.second << " ";
    }
    cout << "\n使用迭代器遍历 Value: ";
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        cout << iter->second << " " ;
    }
    cout << "\n使用结构化绑定遍历 Value: ";
    for (auto &[_, value] : map)
    {
        cout << value << " ";
    }
    cout << endl;

    return 0;
}
