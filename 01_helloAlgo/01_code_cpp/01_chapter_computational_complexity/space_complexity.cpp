/* 包含的头文件 */
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

/* 链表节点 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {
    }
};

/* 二叉树节点结构体 */
struct TreeNode {
    int val{};
    int height = 0;
    TreeNode *parent{};
    TreeNode *left{};
    TreeNode *right{};
    TreeNode() = default;
    explicit TreeNode(int x, TreeNode *parent = nullptr) : val(x), parent(parent) {
    }
};

/* 函数 */
int func()
{
    // 执行某些操作
    return 0;
}

/* 常数阶 */
void constant(int n)
{
    // 常量、变量、对象占用 O(1) 空间
    const int a = 0;
    int b = 0;
    vector<int> nums(10000);
    ListNode node(0);
    // 循环中的变量占用 O(1) 空间
    for (int i = 0; i < n; i++)
    {
        int c = 0;
    }
    // 循环中的函数占用 O(1) 空间
    for (int i = 0; i < n; i++)
    {
        func();
    }
}

/* 线性阶 */
void linear(int n) {
    // 长度为 n 的数组占用 O(n) 空间
    vector<int> nums(n);
    // 长度为 n 的列表占用 O(n) 空间
    vector<ListNode> nodes;
    for (int i = 0; i < n; i++) {
        nodes.push_back(ListNode(i));
    }
    // 长度为 n 的哈希表占用 O(n) 空间
    unordered_map<int, string> map;
    for (int i = 0; i < n; i++) {
        map[i] = to_string(i);
    }
}

/* 线性阶（递归实现） */
void linearRecur(int n) {
    cout << "递归 n = " << n << endl;
    if (n == 1)
        return;
    linearRecur(n - 1);
}

/* 平方阶 */
void quadratic(int n) {
    // 二维列表占用 O(n^2) 空间
    vector<vector<int>> numMatrix;
    for (int i = 0; i < n; i++) {
        vector<int> tmp;
        for (int j = 0; j < n; j++) {
            tmp.push_back(0);
        }
        numMatrix.push_back(tmp);
    }
}

/* 平方阶（递归实现） */
int quadraticRecur(int n) {
    if (n <= 0)
        return 0;
    vector<int> nums(n);
    cout << "递归 n = " << n << " 中的 nums 长度 = " << nums.size() << endl;
    return quadraticRecur(n - 1);
}

/* 指数阶（建立满二叉树） */
TreeNode *buildTree(int n) {
    if (n == 0)
        return nullptr;
    TreeNode *root = new TreeNode();
    root->left = buildTree(n - 1);
    root->right = buildTree(n - 1);
    return root;
}

/* 打印树的根节点值 */
// https://www.techiedelight.com/c-program-print-binary-tree/
struct Trunk
{
    Trunk *prev;
    string str;
 
    Trunk(Trunk *prev, string str)
    {
        this->prev = prev;
        this->str = str;
    }
};
 
// Helper function to print branches of the binary tree
void showTrunks(Trunk *p)
{
    if (p == nullptr) {
        return;
    }
 
    showTrunks(p->prev);
    cout << p->str;
}
 
void printTree(TreeNode* root, Trunk *prev, bool isRight)
{
    if (root == nullptr) {
        return;
    }
 
    string prev_str = "    ";
    Trunk *trunk = new Trunk(prev, prev_str);
 
    printTree(root->right, trunk, true);
 
    if (!prev) {
        trunk->str = "——— ";
    }
    else if (isRight)
    {
        trunk->str = ".—— ";
        prev_str = "   |";
    }
    else {
        trunk->str = "`—— ";
        prev->str = "    ";
    }
 
    showTrunks(trunk);
    cout << root->val << endl;
 
    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "   |";
    printTree(root->left, trunk, false);
}

/* 释放二叉树内存 */
void freeMemoryTree(TreeNode *root) {
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = 5;
    // 常数阶
    cout << "常数阶 O(1)：" << endl;
    constant(n);

    // 线性阶
    cout << "线性阶 O(n)：" << endl;
    linear(n);
    linearRecur(n);

    // 平方阶
    cout << "平方阶 O(n^2)：" << endl;
    quadratic(n);
    quadraticRecur(n);

    // 指数阶
    cout << "指数阶 O(2^n)：" << endl;
    TreeNode *root = buildTree(n);
    // 打印树的根节点值
    printTree(root, nullptr, false);
    // 释放树节点的内存
    freeMemoryTree(root);
    
    return 0;
}
