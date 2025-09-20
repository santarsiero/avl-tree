#ifndef TRAVERSAL_H
#define TRAVERSAL_H

#include "TreeNode.h"
#include <vector>
#include <string>
using namespace std;

class Traversal {
public:
    void SearchID(TreeNode* root, int id);
    void SearchName(TreeNode* root, string name);
    void inOrder(TreeNode* root);
    void preOrder(TreeNode* root);
    void postOrder(TreeNode* root);
    void LevelCount(TreeNode* root);

private:
    TreeNode* NodeSearch(TreeNode* root, int id);
    void NodeSearch(TreeNode* root, string name, vector<int>& ids);
    void InO_Search(TreeNode* root, vector<string>& names);
    void PreO_Search(TreeNode* root, vector<string>& names);
    void PostO_Search(TreeNode* root, vector<string>& names);
};

#endif //TRAVERSAL_H
