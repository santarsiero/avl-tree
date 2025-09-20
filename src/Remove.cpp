
#include <iostream>
#include <string>
#include "Remove.h"

using namespace std;


bool Remove::child_is_left(TreeNode* node){
    if(node->parent == nullptr){
        return false;
    }
    return (node->idnum < node->parent->idnum);
}

TreeNode* Remove::successor(TreeNode* node){
    if(node == nullptr){
        return nullptr;
    }
    while(node->left != nullptr){
        node = node->left;
    }
    return node;
}


TreeNode* Remove::NodeSearch(TreeNode* root, int id){
    if (root == nullptr){
        return nullptr;
    }
    if (root->idnum == id){
        return root;
    }
    if (root->idnum < id){
        return NodeSearch(root->right, id);
    }
    return NodeSearch(root->left, id);
}


TreeNode* Remove::remove(TreeNode*& root, int id, bool isRecursiveCall){
if(!isRecursiveCall){
    TreeNode* intree = NodeSearch(root, id);
    if(intree == nullptr){
        cout << "unsuccessful" << endl;
        return root;
    }
}

    if(root == nullptr){
        cout << "unsuccessful" << endl;
        return nullptr;
    }

    // Search for node to delete
    if(id < root->idnum){
        root->left = remove(root->left, id, true);
    }
    else if(id > root->idnum){
        root->right = remove(root->right, id, true);
    }
    else{
        // Case 1: No children
        if(root->left == nullptr && root->right == nullptr){
            delete root;
            if(!isRecursiveCall && root != nullptr){
                cout << "successful" << endl;
            }
            root->height = 1 + max((root->left ? root->left->height : 0),(root->right ? root->right->height : 0));
            return nullptr;
        }
        // Case 2: One child (right)
        if(root->left == nullptr){
            TreeNode* temp = root->right;
            temp->parent = root->parent;
            delete root;
            if(!isRecursiveCall && root != nullptr){
                cout << "successful" << endl;
            }
            root->height = 1 + max((root->left ? root->left->height : 0),(root->right ? root->right->height : 0));
            return temp;
        }
        // Case 3: One child (left)
        if(root->right == nullptr){
            TreeNode* temp = root->left;
            temp->parent = root->parent;
            delete root;
            if(!isRecursiveCall && root != nullptr){
                cout << "successful" << endl;
            }
            root->height = 1 + max((root->left ? root->left->height : 0),(root->right ? root->right->height : 0));
            return temp;
        }
        // Case 4: Two children
        TreeNode* suc = successor(root->right);
        root->name = suc->name;
        root->idnum = suc->idnum;
        root->right = remove(root->right, suc->idnum, true);
        if(!isRecursiveCall && root != nullptr){
            cout << "successful" << endl;
        }
        root->height = 1 + max((root->left ? root->left->height : 0),(root->right ? root->right->height : 0));
        return root;
    }

    // Update height after removal
    if(root != nullptr){
        root->height = 1 + max((root->left ? root->left->height : 0),(root->right ? root->right->height : 0));
    }
    if(!isRecursiveCall && root != nullptr){
        cout << "successful" << endl;
    }

    return root;
}


TreeNode* Remove::search(TreeNode* root, int& counter, int num){
    if(root == nullptr){
        return nullptr;
    }
    TreeNode* leftResult = search(root->left, counter, num);
    if(leftResult != nullptr){
        return leftResult;
    }
    if(counter == num){
        return root;
    }
    counter++;
    return search(root->right, counter, num);
}


TreeNode* Remove::removeInorder(TreeNode* root, int num){
    int counter = 0;
    TreeNode* node = search(root, counter, num);
    if(node == nullptr){
        cout << "unsuccessful" << endl;
        return root;
    }
    //if(node->left == nullptr && node->right == nullptr && node->parent!=nullptr){
    //    cout << "successful" << endl;
    //}
    return remove(root, node->idnum);
}
