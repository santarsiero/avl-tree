#ifndef REMOVE_H
#define REMOVE_H

#include "TreeNode.h"

class Remove {
public:
    TreeNode* remove(TreeNode*& root, int id, bool isRecursiveCall = false);
    TreeNode* removeInorder(TreeNode* root, int num);

private:
    TreeNode* NodeSearch(TreeNode* root, int id);
    bool child_is_left(TreeNode* node);
    TreeNode* successor(TreeNode* node);
    TreeNode* search(TreeNode* root, int& counter, int num);
};

#endif //REMOVE_H
