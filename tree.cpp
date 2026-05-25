#include<iostream>
using namespace std;

class Node{
    public:
    int x;
    Node* left;
    Node* right;
    int Height;
    
    Node() {
        left = right = nullptr;
        Height = 0;
    }

    Node(int value) {
        x = value;
        left = right = nullptr;
        Height = 0;
    }
};

class Tree{
    Node* root;
    
    public:
    Tree() {
        root = nullptr;
    }

    Node* rotateLeft(Node* j) {
        Node* k = j->right;
        j->right = k->left;
        k->left = j;
        j->Height = max(getHeight(j->left), getHeight(j->right)) + 1;
        k->Height = max(getHeight(k->left), getHeight(k->right)) + 1;
        return k;
    }

    Node* rotateRight(Node* j) {
        Node* k = j->left;
        j->left = k->right;
        k->right = j;
        j->Height = max(getHeight(j->left), getHeight(j->right)) + 1;
        k->Height = max(getHeight(k->left), getHeight(k->right)) + 1;
        return k;
    }

    Node* insert(int x, Node* rootx) {
        if (rootx == nullptr) {
            return new Node(x);
        }

        if (x < rootx->x) {
            rootx->left = insert(x, rootx->left);
        } else if (x > rootx->x) {
            rootx->right = insert(x, rootx->right);
        } else {
            cout << "Duplicate Found" << endl;
            return rootx;
        }

        rootx->Height = max(getHeight(rootx->left), getHeight(rootx->right)) + 1;

        int balanceFactor = getHeight(rootx->left) - getHeight(rootx->right);

        // Left Heavy
        if (balanceFactor > 1 && x < rootx->left->x) {
            return rotateRight(rootx);
        }

        // Right Heavy
        if (balanceFactor < -1 && x > rootx->right->x) {
            return rotateLeft(rootx);
        }

        // Left Right Case
        if (balanceFactor > 1 && x > rootx->left->x) {
            rootx->left = rotateLeft(rootx->left);
            return rotateRight(rootx);
        }

        // Right Left Case
        if (balanceFactor < -1 && x < rootx->right->x) {
            rootx->right = rotateRight(rootx->right);
            return rotateLeft(rootx);
        }

        return rootx;
    }

    void insert(int x) {
        root = insert(x, root);
    }

    int getHeight(Node* node) {
        if (node == nullptr) {
            return -1;
        }
        return node->Height;
    }

    void inOrderTraversal(Node* node) {
        if (node != nullptr) {
            inOrderTraversal(node->left);
            cout << node->x << " ";
            inOrderTraversal(node->right);
        }
    }

    void display() {
        inOrderTraversal(root);
        cout << endl;
    }
};

int main() {
    Tree tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    cout << "In-order Traversal: ";
    tree.display();

    return 0;
}
