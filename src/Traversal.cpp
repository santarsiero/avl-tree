#include <iostream>
#include <string>
#include "Traversal.h"
#include <vector>

using namespace std;

TreeNode* Traversal::NodeSearch(TreeNode* root, int id){
    if(root == nullptr){
        return nullptr;
    }
    if(root->idnum == id){
        return root;
    }
    if(id > root->idnum){
        return NodeSearch(root->right, id);
    }
    return NodeSearch(root->left, id);
}

void Traversal::SearchID(TreeNode* root, int id){
    TreeNode* node = NodeSearch(root, id);
    if(node == nullptr){
        cout << "unsuccessful" << endl;
        return;
    }
    cout << node->name << endl;
}

void Traversal::NodeSearch(TreeNode* root, string name, vector<int>& ids){
    if(root == nullptr){
        return;
    }
    if(root->name == name){
        ids.push_back(root->idnum);
    }
    NodeSearch(root->left, name, ids);
    NodeSearch(root->right, name, ids);
}

void Traversal::SearchName(TreeNode* root, string name){
    vector<int> ids;
    NodeSearch(root, name, ids);
    if(ids.empty()){
        cout << "unsuccessful" << endl;
    } else{
        for(int i : ids){
            cout << i << endl;
        }
    }
}

void Traversal::InO_Search(TreeNode* root, vector<string>& names){
    if(root == nullptr){
        return;
    }
    InO_Search(root->left, names);
    names.push_back(root->name);
    InO_Search(root->right, names);
}

void Traversal::inOrder(TreeNode* root){
    vector<string> names;
    InO_Search(root, names);
    for(size_t i = 0; i < names.size(); i++){
        cout << names[i];
        if(i < names.size() - 1){
            cout << ", ";
        }
    }
    cout << endl;
}

void Traversal::PreO_Search(TreeNode* root, vector<string>& names){
    if(root == nullptr){
        return;
    }
    names.push_back(root->name);
    PreO_Search(root->left, names);
    PreO_Search(root->right, names);
}

void Traversal::preOrder(TreeNode* root){
    vector<string> names;
    PreO_Search(root, names);
    for(size_t i = 0; i < names.size(); i++){
        cout << names[i];
        if(i < names.size() - 1){
            cout << ", ";
        }
    }
    cout << endl;
}

void Traversal::PostO_Search(TreeNode* root, vector<string>& names){
    if(root == nullptr){
        return;
    }
    PostO_Search(root->left, names);
    PostO_Search(root->right, names);
    names.push_back(root->name);
}

void Traversal::postOrder(TreeNode* root){
    vector<string> names;
    PostO_Search(root, names);
    for(size_t i = 0; i < names.size(); i++){
        cout << names[i];
        if(i < names.size() - 1){
            cout << ", ";
        }
    }
    cout << endl;
}

void Traversal::LevelCount(TreeNode* root){
    if(root == nullptr){
        cout << 0 << endl;
    }
    else{
        cout << root->height << endl;
    }
}
