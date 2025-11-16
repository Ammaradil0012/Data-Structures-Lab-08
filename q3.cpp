#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Student {
public:
    string name;
    int roll;
    int score;

    Student() {
        name = "";
        roll = 0;
        score = 0;
    }

    Student(string n, int r, int s) {
        name = n;
        roll = r;
        score = s;
    }
};

class Node {
public:
    Student s;
    Node* left;
    Node* right;

    Node(Student ss) {
        s = ss;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insert(Node* node, Student s) {
        if (node == NULL) {
            return new Node(s);
        }
        else if (s.name < node->s.name) {
            node->left = insert(node->left, s);
        }
        else if (s.name > node->s.name) {
            node->right = insert(node->right, s);
        }
        return node;
    }

    void insert(Student s) {
        root = insert(root, s);
    }

    Node* search(Node* node, string name) {
        if (node == NULL || node->s.name == name) {
            return node;
        }
        else if (name < node->s.name) {
            return search(node->left, name);
        }
        else {
            return search(node->right, name);
        }
    }

    Node* search(string name) {
        return search(root, name);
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

    Node* deleteByName(Node* node, string name) {
        if (node == NULL) {
            return node;
        }

        if (name < node->s.name) {
            node->left = deleteByName(node->left, name);
        }
        else if (name > node->s.name) {
            node->right = deleteByName(node->right, name);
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
                node->s = t->s;
                node->right = deleteByName(node->right, t->s.name);
            }
        }

        return node;
    }

    void deleteByName(string name) {
        root = deleteByName(root, name);
    }

    void collectnamelow(Node* node, string names[], int &count) {
        if (node == NULL) {
            return;
        }
        collectnamelow(node->left, names, count);
        if (node->s.score < 10) {
            names[count++] = node->s.name;
        }
        collectnamelow(node->right, names, count);
    }

    void deletelowscore() {
        string names[100];
        int count = 0;
        collectnamelow(root, names, count);
        for (int i = 0; i < count; i++) {
            root = deleteByName(root, names[i]);
        }
    }

    int getMaxScore(Node* node) {
        if (node == NULL) {
            return -1;
        }
        int leftMax = getMaxScore(node->left);
        int rightMax = getMaxScore(node->right);
        int cur = node->s.score;
        int m = cur;
        if (leftMax > m) {
            m = leftMax;
        }
        if (rightMax > m) {
            m = rightMax;
        }
        return m;
    }

    int getMaxScore() {
        return getMaxScore(root);
    }

    void printMaxScore(Node* node, int maxScore) {
        if (node == NULL) {
            return;
        }
        printMaxScore(node->left, maxScore);
        if (node->s.score == maxScore) {
            cout << "Name: " << node->s.name << ", Roll: " << node->s.roll << ", Score: " << node->s.score << endl;
        }
        printMaxScore(node->right, maxScore);
    }

    void printMaxScore() {
        int maxScore = getMaxScore();
        if (maxScore < 0) {
            cout << "Tree is empty." << endl;
        }
        else {
            cout << "Students with max score (" << maxScore << "):" << endl;
            printMaxScore(root, maxScore);
        }
    }

    void inorder(Node* node) {
        if (node == NULL) {
            return;
        }
        inorder(node->left);
        cout << "Name: " << node->s.name << ", Roll: " << node->s.roll << ", Score: " << node->s.score << endl;
        inorder(node->right);
    }

    void printAll() {
        if (root == NULL) {
            cout << "Tree is empty." << endl;
        }
        else {
            inorder(root);
        }
    }
};

int main() {
    srand(time(0));

    Student arr[10] = {
        Student("Ali", 1, 15),
        Student("Sara", 2, 8),
        Student("Bilal", 3, 19),
        Student("Hina", 4, 5),
        Student("Usman", 5, 12),
        Student("Zara", 6, 9),
        Student("Omar", 7, 20),
        Student("Nida", 8, 7),
        Student("Fahad", 9, 25),
        Student("Kiran", 10, 11)
    };

    BST tree;
    bool used[10] = {false};
    int inserted = 0;

    while (inserted < 7) {
        int idx = rand() % 10;
        if (!used[idx]) {
            tree.insert(arr[idx]);
            used[idx] = true;
            inserted++;
        }
    }

    cout << "All students currently in BST:" << endl;
    tree.printAll();
    cout << endl;

    string searchName = "Ali";
    Node* res = tree.search(searchName);
    if (res != NULL) {
        cout << "Search result for " << searchName << ": ";
        cout << "Name: " << res->s.name << ", Roll: " << res->s.roll << ", Score: " << res->s.score << endl;
    }
    else {
        cout << searchName << " not found in BST." << endl;
    }
    cout << endl;

    cout << "Deleting students with score < 10" << endl;
    tree.deletelowscore();
    cout << "BST after deletion:" << endl;
    tree.printAll();
    cout << endl;

    tree.printMaxScore();

    return 0;
}
