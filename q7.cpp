#include <iostream>
#include <vector>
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

    void inorder(Node* node, vector<int> &v) {
        if (node == NULL) {
            return;
        }
        inorder(node->left, v);
        v.push_back(node->key);
        inorder(node->right, v);
    }

    double getMedian() {
        vector<int> v;
        inorder(root, v);
        int n = v.size();
        if (n == 0) {
            return 0;
        }
        if (n % 2 == 1) {
            int idx = n / 2;
            return v[idx];
        }
        else {
            int idx1 = n / 2 - 1;
            int idx2 = n / 2;
            return (v[idx1] + v[idx2]) / 2.0;
        }
    }
};

int main() {
    BST t;

    t.insert(20);
    t.insert(10);
    t.insert(30);
    t.insert(5);
    t.insert(15);
    t.insert(25);
    t.insert(35);

    double med = t.getMedian();
    cout << "Median: " << med << endl;

    return 0;
}
