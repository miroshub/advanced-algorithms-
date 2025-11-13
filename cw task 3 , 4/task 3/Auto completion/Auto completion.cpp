// Auto completion.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <algorithm>
#include <string>
#include<fstream>
using namespace std;
class Node {
public:
    string key;
    Node* left; // left child 
    Node* right; // right child 
    int height;

    Node(string k) {
        key = k;
        left = right = nullptr;
        height = 1; //Leaf Node so height by default is 1 
    }
 
};

class avl {
private:
    Node* root;

    int height(Node* node) {
        if (node == nullptr) {
            return 0;
        }
            return node->height;
    }
    int balancefactor(Node* node){
        if (node == nullptr) {
            return 0;
      }
        return height(node->left) - height(node->right);
    }
    void newheight(Node* node){
        if (node != nullptr) {
            node->height = 1 + max(height(node->left), height(node->right));
        }
    }
    Node* rightrotation(Node* y){
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        newheight(y);
        newheight(x);

        return x; // new root;
    }
    Node* leftrotation(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        newheight(x);
        newheight(y);

        return y; // new root 
    }
    Node* insert(Node* node , string key) {
        if (node == nullptr) {
            return new Node(key);
        }
        // Inserting left Tree
        if (key < node->key) {
            node->left = insert(node->left, key);
        //Inserting right Tree
        } else if (key>node->key){
            node->right = insert(node->right, key);
        }
        else
            return node;
        newheight(node);
    
    int bf = balancefactor(node);

    // Left Left
    if (bf > 1 && key < node->left->key ) {
        return rightrotation(node);
    }
    // Right Right
    else if (bf < -1 && key > node->right->key) {
        return leftrotation(node);

    }
    // Left Right 
    else if (bf > 1 && key>node->left->key) {
        node->left = leftrotation(node->left);
        return rightrotation(node);

    }
    // Right Left
    else if (bf < -1 && key < node->right->key) {
        node->right = rightrotation(node->right);
        return leftrotation(node);
    }
    return node;
}
    bool start(string word, string prefix) {
        if (word.length() < prefix.length()) {
            return false;
        }
        for (int i = 0; i < prefix.length(); i++) {
            if (word[i] != prefix[i]) {
                return false;
            }
        }
        return true;
    }
    void prefixTraversal(Node* node, string prefix, int& count, int limit=20) {
        if (node == nullptr) {
            return;
        }
        
        prefixTraversal(node->left, prefix, count, limit);//left subtree traversal

        if (start(node->key, prefix)) {
            if (count < limit) {
                cout << " " << node->key << endl;
            }
            count++;
        }
        prefixTraversal(node->right, prefix, count, limit);// right tree traversal.
    }
   



public:

    avl() {
        root = nullptr;
    }

    void insertword(string key) {
        root = insert(root, key);
    }
    void findprefix(string prefix) {
        if (root == nullptr || prefix.empty()) {
            cout << "no match";
        }
        int totalMatches = 0;

        prefixTraversal(root, prefix, totalMatches);

        if (totalMatches == 0) {
            cout << "No matches found." << endl;
        }
        else if (totalMatches > 20) {
            cout << "   and " << (totalMatches - 20) << " more" << endl;
        }
    }
    

};

int main()
{
    avl tree;

    ifstream file("dict.txt");


    if(!file.is_open()) {
        cout << "Error: Could not open words.txt file.\n";
        return 0;
    }

    // Load dictionary into the AVL tree
    string word;
    while (file >> word) {
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        tree.insertword(word);
    }
    file.close();
    cout << "Dictionary loaded successfully!\n";

    // User search loop
    string prefix;
    while (true) {
        cout << "\nEnter a prefix (or press Enter to quit): ";
        getline(cin, prefix);
        if (prefix.empty())
            break;

        transform(prefix.begin(), prefix.end(), prefix.begin(), ::tolower);

        cout << "Matches for \"" << prefix << "\":\n";
        tree.findprefix(prefix);
    }


}
