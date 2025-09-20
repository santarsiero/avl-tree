#include <iostream>
#include <string>
#include "TreeNode.h"

using namespace std;


TreeNode::TreeNode() : name(""), idnum(0), parent(nullptr), height(1), left(nullptr), right(nullptr){}


TreeNode::TreeNode(string name, int IDnum, TreeNode* parent) : name(name), idnum(IDnum), parent(parent), height(1), left(nullptr), right(nullptr){}


int TreeNode::get_height(TreeNode* node){
    if(node == nullptr){
        return 0;}
    return 1 + max((node->left ? node->left->height : 0),(node->right ? node->right->height : 0));
}


int TreeNode::get_balance_factor(TreeNode* node){
    if(node == nullptr){
        return 0;
    }
    return get_height(node->left) - get_height(node->right);
}


TreeNode* TreeNode::rotateLeft(TreeNode* node){
    if(node == nullptr || node->right == nullptr){
        return node;
    }

    TreeNode* newRoot = node->right;
    TreeNode* temp = newRoot->left;

    newRoot->left = node;
    node->right = temp;

    newRoot->parent = node->parent;
    node->parent = newRoot;
    if(temp != nullptr){
        temp->parent = node;
    }

    node->height = get_height(node);
    newRoot->height = get_height(newRoot);

    return newRoot;
}


TreeNode* TreeNode::rotateRight(TreeNode* node){
    if(node == nullptr || node->left == nullptr){
        return node;
    }

    TreeNode* newRoot = node->left;
    TreeNode* temp = newRoot->right;

    newRoot->right = node;
    node->left = temp;

    newRoot->parent = node->parent;
    node->parent = newRoot;
    if(temp != nullptr){
        temp->parent = node;
    }

    node->height = get_height(node);
    newRoot->height = get_height(newRoot);

    return newRoot;
}


TreeNode* TreeNode::rotate(TreeNode* root, int balance){
    if(balance > 1){
        if(get_balance_factor(root->left) < 0){
            root->left = rotateLeft(root->left);
        }
        root = rotateRight(root);
    }
    else if(balance < -1){
        if(get_balance_factor(root->right) > 0){
            root->right = rotateRight(root->right);
        }
        root = rotateLeft(root);
    }

    root->height = get_height(root);
    if(root->left){
        root->left->parent = root;
    }
    if(root->right){
        root->right->parent = root;
    }

    return root;
}

TreeNode* TreeNode::inserting(TreeNode* root, TreeNode* parent, string name, int idnum){
    if(root == nullptr){
        return new TreeNode(name, idnum, parent);
    }

    if(idnum > root->idnum){
        root->right = inserting(root->right, root, name, idnum);
        if(root->right){
            root->right->parent = root;
        }
    }
    else{
        root->left = inserting(root->left, root, name, idnum);
        if(root->left){
            root->left->parent = root;
        }
    }

    root->height = get_height(root);
    int balance = get_balance_factor(root);
    if(balance > 1 || balance < -1){
        root = rotate(root, balance);
    }

    return root;
}

bool TreeNode::is_double(TreeNode* root, int id){
    if(root == nullptr){
        return false;
    }
    if(root->idnum == id){
        return true;
    }
    if(id > root->idnum){
        return is_double(root->right, id);
    }
    return is_double(root->left, id);
}

void TreeNode::insert(TreeNode*& root, string name, int ID){
    if(is_double(root, ID)){
        cout << "unsuccessful" << endl;
        return;
    }

    root = inserting(root, nullptr, name, ID);
    root->parent = nullptr;
    cout << "successful" << endl;
}
