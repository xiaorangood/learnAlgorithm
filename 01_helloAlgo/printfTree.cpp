/* 包含的头文件 */
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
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

/* 释放二叉树内存 */
void freeMemoryTree(TreeNode *root)
{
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

    TreeNode *root = new TreeNode(0);
    root->left = new TreeNode(1);
    root->right = new TreeNode(2);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(4);
    root->right->left = new TreeNode(5);
    root->right->right = new TreeNode(6);
    root->left->left->left = new TreeNode(7);
    root->left->left->right = new TreeNode(8);
    root->left->right->left = new TreeNode(9);
    root->left->right->right = new TreeNode(10);
    root->right->left->left = new TreeNode(11);
    root->right->left->right = new TreeNode(12);
    root->right->right->left = new TreeNode(13);
    root->right->right->right = new TreeNode(14);

    root->left->left->left->left = new TreeNode(15);
    root->left->left->left->right = new TreeNode(16);
    root->left->left->right->left = new TreeNode(17);
    root->left->left->right->right = new TreeNode(18);
    root->left->right->left->left = new TreeNode(19);
    root->left->right->left->right = new TreeNode(20);
    root->left->right->right->left = new TreeNode(21);
    root->left->right->right->right = new TreeNode(22);
    root->right->left->left->left = new TreeNode(23);
    root->right->left->left->right = new TreeNode(24);
    root->right->left->right->left = new TreeNode(25);
    root->right->left->right->right = new TreeNode(26);
    root->right->right->left->left = new TreeNode(27);
    root->right->right->left->right = new TreeNode(28);
    root->right->right->right->left = new TreeNode(29);
    root->right->right->right->right = new TreeNode(30);

    // 打印树的根节点值
    printTree(root, nullptr, false);
    // 释放树节点的内存
    freeMemoryTree(root);

    return 0;
}
