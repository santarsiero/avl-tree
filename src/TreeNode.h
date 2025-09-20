#ifndef TREENODE_H
#define TREENODE_H

#include <string>
using namespace std;

class TreeNode {
public:
    string name;
    int idnum;
    TreeNode* parent;
    int height;
    TreeNode* left;
    TreeNode* right;

    void insert(TreeNode*& root, string name, int ID);
    TreeNode();

private:
    TreeNode(string name, int IDnum, TreeNode* parent = nullptr);
    int get_height(TreeNode* node);
    int get_balance_factor(TreeNode* node);
    TreeNode* rotateLeft(TreeNode* node);
    TreeNode* rotateRight(TreeNode* node);
    TreeNode* rotate(TreeNode* root, int balance);
    TreeNode* inserting(TreeNode* root, TreeNode* parent, string name, int idnum);
    bool is_double(TreeNode* root, int id);
};

#endif  // TREENODE_H
