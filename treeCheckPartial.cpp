#include <iostream>
#include<queue>
using namespace std;



class Node {
public:
    int x;
    Node* left;
    Node* right;
    
    Node(int y) {
        x = y; // Corrected initialization
        left = right = nullptr;
    }
};

class Tree {
public:
    Node* root;

    Tree() {
        root = nullptr;
    }

    void insert(Node*& rootx, int x) {
        if (rootx == nullptr) {
            rootx = new Node(x);
            return;
        }
        if (x < rootx->x) {
            insert(rootx->left, x);
        } else if (x > rootx->x) {
            insert(rootx->right, x);
        }
    }

    void inorder(Node* rootx) {
        if (rootx != nullptr) {
            inorder(rootx->left);
            cout << rootx->x << " ";
            inorder(rootx->right);
        }
    }

    void bfs(Node*rootx){
        queue<Node*> q1;
        q1.push(rootx);
        while(!q1.empty()){
            Node*current=q1.front();
            q1.pop();
            if(current==nullptr){
                continue;
            }
            cout<<current->x;
            q1.push(current->left);
            q1.push(current->right);
        }
    }
};

int main() {
    Tree t1;
    t1.insert(t1.root, 5);
    t1.insert(t1.root, 6);
    t1.insert(t1.root, 4);
    t1.insert(t1.root, 3);
    t1.insert(t1.root, 2);
    t1.insert(t1.root, 1);
    t1.bfs(t1.root);
    t1.inorder(t1.root);
    return 0;
}
