#include <iostream>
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

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insert(Node* node, int key) {
        if (node == NULL) {
            return new Node(key);
        }
        else if (key < node->key) {
            node->left = insert(node->left, key);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key);
        }
        return node;
    }

    void insert(int key) {
        root = insert(root, key);
    }

    int countInRange(Node* node, int a, int b) {
        if (node == NULL) {
            return 0;
        }

        if (node->key < a) {
            return countInRange(node->right, a, b);
        }
        else if (node->key > b) {
            return countInRange(node->left, a, b);
        }
        else {
            int leftCount = countInRange(node->left, a, b);
            int rightCount = countInRange(node->right, a, b);
            return 1 + leftCount + rightCount;
        }
    }

    int countInRange(int a, int b) {
        return countInRange(root, a, b);
    }
};

int main() {
    BST t;
    t.insert(10);
    t.insert(5);
    t.insert(1);
    t.insert(50);
    t.insert(40);
    t.insert(100);

    int a = 5;
    int b = 45;

    int result = t.countInRange(a, b);
    cout << "Count: " << result << endl;

    return 0;
}
