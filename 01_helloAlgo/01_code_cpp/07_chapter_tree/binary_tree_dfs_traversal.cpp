#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

enum Order
{
    PREORDER,
    INORDER,
    POSTORDER
};
/* 二叉树节点结构体 */
struct TreeNode
{
    int val;         // 节点值
    TreeNode *left;  // 左子节点指针
    TreeNode *right; // 右子节点指针
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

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
    if (p == nullptr)
    {
        return;
    }

    showTrunks(p->prev);
    cout << p->str;
}

/**
 * 打印二叉树
 * This tree printer is borrowed from TECHIE DELIGHT
 * https://www.techiedelight.com/c-program-print-binary-tree/
 */
void printTree(TreeNode *root, Trunk *prev, bool isRight)
{
    if (root == nullptr)
    {
        return;
    }

    Trunk *trunk = new Trunk(prev, "    ");

    printTree(root->right, trunk, true);

    if (!prev)
    {
        trunk->str = "——— ";
    }
    else if (isRight)
    {
        trunk->str = ".—— ";
        prev->str = "    ";
    }
    else
    {
        trunk->str = "`—— ";
        prev->str = "    ";
    }

    showTrunks(trunk);
    cout << root->val << endl;


    if (isRight)
    {
        if(prev) {  // 三层添加
            prev->str = "   |";
        }
        trunk->str = "   |"; // 四层添加
    }
    else
    {
        trunk->str = "   |"; // 三层添加
    }
    printTree(root->left, trunk, false);
}

/* 将列表反序列化为二叉树：递归 */
TreeNode *vectorToTreeDFS(vector<int> &arr, int i) {
    if (i < 0 || i >= arr.size() || arr[i] == INT_MAX) {
        return nullptr;
    }
    TreeNode *root = new TreeNode(arr[i]);
    root->left = vectorToTreeDFS(arr, 2 * i + 1);
    root->right = vectorToTreeDFS(arr, 2 * i + 2);
    return root;
}

/* 将列表反序列化为二叉树 */
TreeNode *vectorToTree(vector<int> arr) {
    return vectorToTreeDFS(arr, 0);
}

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "[";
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
    cout << "]" << endl;
}

/* 释放二叉树内存 */
void freeMemoryTree(TreeNode *root) {
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
}

vector<int> traversal(TreeNode *root, Order order)
{
    vector<int> result;
    if (root == nullptr)
        return result;

    stack<pair<TreeNode *, bool>> stk;
    stk.push({root, false});

    while (!stk.empty())
    {
        auto [node, visited] = stk.top();
        stk.pop();

        if (!node)
            continue;

        if (visited)
        {
            result.push_back(node->val);
        }
        else
        {
            // 根据遍历顺序决定入栈顺序
            switch (order)
            {
            case PREORDER:
                stk.push({node->right, false});
                stk.push({node->left, false});
                stk.push({node, true});
                break;
            case INORDER:
                stk.push({node->right, false});
                stk.push({node, true});
                stk.push({node->left, false});
                break;
            case POSTORDER:
                stk.push({node, true});
                stk.push({node->right, false});
                stk.push({node->left, false});
                break;
            }
        }
    }
    return result;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化二叉树 */
    // 这里借助了一个从数组直接生成二叉树的函数
    TreeNode *root = vectorToTree(vector<int>{1, 2, 3, 4, 5, 6, 7,8,9,10,11,12,13,14,15});
    cout << endl << "初始化二叉树\n" << endl;
    printTree(root,nullptr,false);

    /* 前序遍历 */
    vector<int> result = traversal(root, PREORDER);
    cout << endl
         << "前序遍历的节点打印序列 = ";
    printVector(result);

    /* 中序遍历 */
    vector<int> result2 = traversal(root, INORDER);
    cout << endl
         << "中序遍历的节点打印序列 = ";
    printVector(result2);

    /* 后序遍历 */
    vector<int> result3 = traversal(root, POSTORDER);
    cout << endl
         << "后序遍历的节点打印序列 = ";
    printVector(result3);

    freeMemoryTree(root);

    return 0;
}
