#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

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
        if (prev)
        { // 三层添加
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

void printTree(TreeNode *root)
{
    printTree(root, nullptr, false);
}

/* 释放二叉树内存 */
void freeMemoryTree(TreeNode *root)
{
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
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

/* 将列表反序列化为二叉树：递归 */
TreeNode *vectorToTreeDFS(vector<int> &arr, int i)
{
    if (i < 0 || i >= arr.size() || arr[i] == INT_MAX)
    {
        return nullptr;
    }
    TreeNode *root = new TreeNode(arr[i]);
    root->left = vectorToTreeDFS(arr, 2 * i + 1);
    root->right = vectorToTreeDFS(arr, 2 * i + 2);
    return root;
}

/* 将列表反序列化为二叉树 */
TreeNode *vectorToTree(vector<int> arr)
{
    return vectorToTreeDFS(arr, 0);
}

vector<TreeNode *> path;
vector<vector<TreeNode *>> res;

/* 前序遍历：例题三 */
void preOrder(TreeNode *root)
{
    // 剪枝
    if (root == nullptr || root->val == 3)
    {
        return;
    }
    // 尝试
    path.push_back(root);
    if (root->val == 7)
    {
        // 记录解
        res.push_back(path);
    }
    preOrder(root->left);
    preOrder(root->right);
    // 回退
    path.pop_back();
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    TreeNode *root = vectorToTree(vector<int>{1, 7, 3, 4, 5, 6, 7});
    cout << "\n初始化二叉树" << endl;
    printTree(root);

    // 前序遍历
    preOrder(root);

    cout << "\n输出所有根节点到节点 7 的路径，要求路径中不包含值为 3 的节点" << endl;
    for (vector<TreeNode *> &path : res)
    {
        vector<int> vals;
        for (TreeNode *node : path)
        {
            vals.push_back(node->val);
        }
        printVector(vals);
    }
    return 0;
}
