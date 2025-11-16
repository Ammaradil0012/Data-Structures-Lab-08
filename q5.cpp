#include <iostream>
#include <climits>
using namespace std;

class Node {
public:
    int key;
    Node* left;
    Node* right;

    Node(int k) {
        key = k;
        left = right = NULL;
    }
};

bool isBST(Node* node, int min, int max) {
    if (node == NULL) {
        return true;
    }

    if (node->key <= min || node->key >= max) {
        return false;
    }

    bool leftOK = isBST(node->left, min, node->key);
    bool rightOK = isBST(node->right, node->key, max);
    return leftOK && rightOK;
}

int main() {
    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(20);
    root->right->left = new Node(9);
    root->right->right = new Node(25);

    if (isBST(root, INT_MIN, INT_MAX)) {
        cout << "It IS a BST." << endl;
    }
    else {
        cout << "It is NOT a BST." << endl;
    }

    return 0;
}

