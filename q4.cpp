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

    Node* search(Node* node, int key) {
        if (node == NULL || node->key == key) {
            return node;
        }
        else if (key < node->key) {
            return search(node->left, key);
        }
        else {
            return search(node->right, key);
        }
    }

    bool search(int key) {
        return search(root, key) != NULL;
    }

    Node* findMin(Node* node) {
        if (node == NULL) {
            return NULL;
        }
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }

    Node* deleteNode(Node* node, int key) {
        if (node == NULL) {
            return node;
        }

        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        }
        else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        }
        else {
            if (node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }
            else if (node->left == NULL) {
                Node* t = node->right;
                delete node;
                return t;
            }
            else if (node->right == NULL) {
                Node* t = node->left;
                delete node;
                return t;
            }
            else {
                Node* t = findMin(node->right);
                node->key = t->key;
                node->right = deleteNode(node->right, t->key);
            }
        }

        return node;
    }

    void deleteKey(int key) {
        root = deleteNode(root, key);
    }

    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

    void preorder(Node* node) {
        if (node == NULL) {
            return;
        }
        cout << node->key << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) {
        if (node == NULL) {
            return;
        }
        postorder(node->left);
        postorder(node->right);
        cout << node->key << " ";
    }

    void printInorder() {
        inorder(root);
        cout << endl;
    }

    void printPreorder() {
        preorder(root);
        cout << endl;
    }

    void printPostorder() {
        postorder(root);
        cout << endl;
    }
};

int main() {
    BST t;

    t.insert(50);
    t.insert(30);
    t.insert(70);
    t.insert(20);
    t.insert(40);
    t.insert(60);
    t.insert(80);

    cout << "Current tree (inorder): ";
    t.printInorder();

    int x;
    cout << "Enter value to search: ";
    cin >> x;

    if (t.search(x)) {
        cout << x << " already exists." << endl;
    }
    else {
        cout << x << " not found. Inserting it." << endl;
        t.insert(x);
    }

    cout << "New tree (inorder): ";
    t.printInorder();

    return 0;
}
