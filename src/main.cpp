#include <iostream>
#include <sstream>
#include "TreeNode.h"
#include "Remove.h"
#include "Traversal.h"
using namespace std;
//test case 6 - removing non existance id prints unsuccesful successful

vector<string> parseInput(string input){
    vector<string> parsed;
    istringstream stream(input);
    string command;
    stream >> command;
    parsed.push_back(command);

    while(isspace(stream.peek())){
        stream.get();
    }

    string name;
    string id;
    if(stream.peek() == '"'){
        char quote;
        stream >> quote;
        getline(stream, name, '"');
        parsed.push_back(name);
    }
    else{
        stream >> name;
        parsed.push_back(name);
    }

    if(stream >> id){
        parsed.push_back(id);
    }

    return parsed;
}


bool is_num(string ID){
    if(ID.size() != 8){
        return false;
    }
    for(char c : ID){
        if(!isdigit(c)){
            return false;
        }
    }
    return true;
}


bool is_name(string name){
    for(char c : name){
        if(!isalpha(c) && c != ' '){
            return false;
        }
    }
    return true;
}


bool is_positive_integer(string str){
    for(char c : str){
        if(!isdigit(c)){
            return false;
        }
    }
    return !str.empty();
}


int main(){
    TreeNode* AVL = nullptr;
    Traversal trav_func = Traversal();
    Remove rem_func = Remove();

    int num_of_inputs = 0;
    //cout << "Enter number of inputs: ";
    cin >> num_of_inputs;
    cin.ignore();

    for(int i = 0; i < num_of_inputs; i++){
        //cout << "Enter input " << i+1 << " out of " << num_of_inputs << ": ";
        string input;
        getline(cin, input);

        vector<string> parsed = parseInput(input);

        if(parsed.empty()){
            cout << "unsuccessful" << endl;
            continue;
        }

        if(parsed[0] == "printInorder"){
            trav_func.inOrder(AVL);
        }
        else if(parsed[0] == "printPreorder"){
            trav_func.preOrder(AVL);
        }
        else if(parsed[0] == "printPostorder"){
            trav_func.postOrder(AVL);
        }
        else if(parsed[0] == "printLevelCount"){
            trav_func.LevelCount(AVL);
        }

        else if(parsed[0] == "insert" && parsed.size() == 3){
            if(is_name(parsed[1]) && is_num(parsed[2])){
                int idnum = stoi(parsed[2]);
                AVL->insert(AVL, parsed[1], idnum);
            }
            else{
                cout << "unsuccessful" << endl;
            }
        }

        else if(parsed.size() == 2){
            if(parsed[0] == "remove"){
                if(is_num(parsed[1])){
                    int idnum = stoi(parsed[1]);
                    AVL = rem_func.remove(AVL, idnum);
                }
                else{
                    cout << "unsuccessful" << endl;
                }
            }
            else if(parsed[0] == "removeInorder"){
                if(is_positive_integer(parsed[1])){
                    int num = stoi(parsed[1]);
                    AVL = rem_func.removeInorder(AVL, num);
                }
                else{
                    cout << "unsuccessful" << endl;
                }
            }
            else if(parsed[0] == "search"){
                if(is_num(parsed[1])){
                    int idnum = stoi(parsed[1]);
                    trav_func.SearchID(AVL, idnum);
                }
                else if(is_name(parsed[1])){
                    trav_func.SearchName(AVL, parsed[1]);
                }
                else{
                    cout << "unsuccessful" << endl;
                }
            }
            else{
                cout << "unsuccessful" << endl;
            }
        }

        else{
            cout << "unsuccessful" << endl;
        }
    }
    return 0;
}
