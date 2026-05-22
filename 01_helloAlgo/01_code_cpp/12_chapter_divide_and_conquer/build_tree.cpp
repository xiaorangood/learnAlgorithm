#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

/* 二叉树节点结构体 */
struct TreeNode
{
    int val{};
    int height = 0;
    TreeNode *parent{};
    TreeNode *left{};
    TreeNode *right{};
    TreeNode() = default;
    explicit TreeNode(int x, TreeNode *parent = nullptr) : val(x), parent(parent)
    {
    }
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

void printVector(const vector<int> &nums)
{
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i];
        if (i != nums.size() - 1)
            cout << ", ";
    }
    cout << "]" << endl;
}

/* 构建二叉树：分治 */
TreeNode *dfs(vector<int> &preorder, unordered_map<int, int> &inorderMap, int i, int l, int r)
{
    // 子树区间为空时终止
    if (r - l < 0)
        return nullptr;
    // 初始化根节点
    TreeNode *root = new TreeNode(preorder[i]);
    // 查询 m ，从而划分左右子树
    int m = inorderMap[preorder[i]];
    // 子问题：构建左子树
    root->left = dfs(preorder, inorderMap, i + 1, l, m - 1);
    // 子问题：构建右子树
    root->right = dfs(preorder, inorderMap, i + 1 + m - l, m + 1, r);
    // 返回根节点
    return root;
}

/* 构建二叉树 */
TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder)
{
    // 初始化哈希表，存储 inorder 元素到索引的映射
    unordered_map<int, int> inorderMap;
    for (int i = 0; i < inorder.size(); i++)
    {
        inorderMap[inorder[i]] = i;
    }
    TreeNode *root = dfs(preorder, inorderMap, 0, 0, inorder.size() - 1);
    return root;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    vector<int> preorder = {3, 9, 2, 1, 7};
    vector<int> inorder = {9, 3, 1, 2, 7};
    cout << "前序遍历 = ";
    printVector(preorder);
    cout << "中序遍历 = ";
    printVector(inorder);

    TreeNode *root = buildTree(preorder, inorder);
    cout << "构建的二叉树为：\n";
    printTree(root);

    return 0;
}
