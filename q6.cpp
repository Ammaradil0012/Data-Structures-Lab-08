#include <iostream>
using namespace std;

class Product {
public:
    int id;
    int qty;

    Product() {
        id = 0;
        qty = 0;
    }
    Product(int i, int q) {
        id = i;
        qty = q;
    }
};

class Node {
public:
    Product p;
    Node* left;
    Node* right;

    Node(Product p1) {
        p = p1;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insert(Node* node, Product p) {
        if (node == NULL) {
            return new Node(p);
        }
        else if (p.id < node->p.id) {
            node->left = insert(node->left, p);
        }
        else if (p.id > node->p.id) {
            node->right = insert(node->right, p);
        }
        return node;
    }

    void insertProduct(int id, int qty) {
        Product p(id, qty);
        root = insert(root, p);
    }

    Node* search(Node* node, int id) {
        if (node == NULL || node->p.id == id) {
            return node;
        }
        else if (id < node->p.id) {
            return search(node->left, id);
        }
        else {
            return search(node->right, id);
        }
    }

    Node* searchProduct(int id) {
        return search(root, id);
    }

    bool updateQuantity(int id, int newQty) {
        Node* n = searchProduct(id);
        if (n == NULL) {
            return false;
        }
        n->p.qty = newQty;
        return true;
    }

    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }
        inorder(node->left);
        cout << "ID: " << node->p.id << ", Qty: " << node->p.qty << endl;
        inorder(node->right);
    }

    void printInventory() {
        if (root == NULL) {
            cout << "inventory is empty" << endl;
        }
        else {
            inorder(root);
        }
    }

    void findMaxQty(Node* node, int &bestId, int &bestQty) {
        if (node == NULL) {
            return;
        }
        if (node->p.qty > bestQty) {
            bestQty = node->p.qty;
            bestId = node->p.id;
        }
        findMaxQty(node->left, bestId, bestQty);
        findMaxQty(node->right, bestId, bestQty);
    }

    bool getMaxprod(int &id, int &qty) {
        if (root == NULL) {
            return false;
        }
        int bestId = -1;
        int bestQty = -1;
        findMaxQty(root, bestId, bestQty);
        id = bestId;
        qty = bestQty;
        return true;
    }
};

int main() {
    BST inventory;

    inventory.insertProduct(101, 5);
    inventory.insertProduct(50, 12);
    inventory.insertProduct(200, 7);
    inventory.insertProduct(150, 20);
    inventory.insertProduct(75, 3);

    cout << "Initial inventory:" << endl;
    inventory.printInventory();
    cout << endl;

    int searchId = 150;
    Node* res = inventory.searchProduct(searchId);
    if (res != NULL) {
        cout << "ID " << res->p.id << ", Qty " << res->p.qty << endl;
    }
    else {
        cout << "Product " << searchId << " not found." << endl;
    }
    cout << endl;

    cout << "Updating quantity" << endl;
    if (inventory.updateQuantity(101, 18)) {
        cout << "Quantity updated" << endl;
    }
    else {
        cout << "Product not found" << endl;
    }
    cout << endl;

    cout << "Inventory after update:" << endl;
    inventory.printInventory();
    cout << endl;

    int maxId, maxQty;
    if (inventory.getMaxprod(maxId, maxQty)) {
        cout << "Product with highest quantity: ID " << maxId << ", Qty " << maxQty << endl;
    }
    else {
        cout << "inventory is empty" << endl;
    }

    return 0;
}
