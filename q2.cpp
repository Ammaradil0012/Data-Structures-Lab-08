#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;
class Combatant {
public:
    int id;
    string name;
    int hp;
    int attack;

    Combatant() {
        id = 0;
        name = "";
        hp = 0;
        attack = 0;
    }
    Combatant(int i, string n, int h, int a) {
        id = i;
        name = n;
        hp = h;
        attack = a;
    }
};
class Node {
public:
    Combatant c;
    Node* left;
    Node* right;

    Node(Combatant c1) {
        c = c1;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insert(Node* node, Combatant c) {
        if (node == NULL) {
            return new Node(c);
        }
        else if (c.id < node->c.id) {
            node->left = insert(node->left, c);
        }
        else if (c.id > node->c.id) {
            node->right = insert(node->right, c);
        }
        return node;
    }

    void insert(Combatant c) {
        root = insert(root, c);
    }

    bool isEmpty() {
        return root == NULL;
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

    Node* getFrontline() {
        return findMin(root);
    }

    Node* deleteNode(Node* node, int id) {
        if (node == NULL) {
            return node;
        }
        if (id < node->c.id) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->c.id) {
            node->right = deleteNode(node->right, id);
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
                node->c = t->c;
                node->right = deleteNode(node->right, t->c.id);
            }
        }

        return node;
    }

    void deleteById(int id) {
        root = deleteNode(root, id);
    }

    void printInorder(Node* node) {
        if (node == NULL) {
            return;
        }
        printInorder(node->left);
        cout << node->c.name << "HP:" << node->c.hp << " Atk:" << node->c.attack <<endl;
        printInorder(node->right);
    }

    void printTeam(string label) {
        cout << label << ": ";
        if (root == NULL) {
            cout << "Empty";
        }
        else {
            printInorder(root);
        }
        cout << endl;
    }
};

int randomBonus() {
    return rand() % 5;
}

int main() {
    srand(time(0));

    BST heroes;
    BST enemies;

    heroes.insert(Combatant(10, "Ammar", 30, 7));
    heroes.insert(Combatant(20, "qasim", 25, 8));
    heroes.insert(Combatant(5, "abbad", 35, 6));
    heroes.insert(Combatant(15, "talal", 28, 7));
    heroes.insert(Combatant(1, "ahmed", 22, 9));

    enemies.insert(Combatant(12, "Ibrahim", 20, 5));
    enemies.insert(Combatant(25, "Hamza", 32, 7));
    enemies.insert(Combatant(3, "Bilal", 18, 4));
    enemies.insert(Combatant(17, "wajih", 27, 8));
    enemies.insert(Combatant(8, "mitesh", 30, 9));
    int roundNum = 1;
    while (!heroes.isEmpty() && !enemies.isEmpty()) {
        cout << "Round " << roundNum << endl;
        heroes.printTeam("Heroes");
        enemies.printTeam("Enemies");
        Node* heroFront = heroes.getFrontline();
        Node* enemyFront = enemies.getFrontline();
        if (heroFront == NULL || enemyFront == NULL) {
            break;
        }
        cout << "Frontline Hero: " << heroFront->c.name << " HP:" << heroFront->c.hp << ", Atk:" << heroFront->c.attack <<endl;
        cout << "Frontline Enemy: " << enemyFront->c.name << " HP:" << enemyFront->c.hp << ", Atk:" << enemyFront->c.attack <<endl;
        int heroDamage = heroFront->c.attack + randomBonus();
        cout << heroFront->c.name << " attacks " << enemyFront->c.name << " for " << heroDamage << " damage." << endl;
        enemyFront->c.hp -= heroDamage;
        if (enemyFront->c.hp < 0) {
            enemyFront->c.hp = 0;
        }
        cout << enemyFront->c.name << " HP is now " << enemyFront->c.hp << endl;
        if (enemyFront->c.hp <= 0) {
            cout << enemyFront->c.name << " has been defeated" << endl;
            int deadId = enemyFront->c.id;
            enemies.deleteById(deadId);
        }

        if (enemies.isEmpty()) {
            cout << "All enemies have been defeated" << endl;
            cout << "Heroes won" << endl;
            break;
        }
        heroFront = heroes.getFrontline();
        enemyFront = enemies.getFrontline();
        if (heroFront == NULL || enemyFront == NULL) {
            break;
        }
        int enemyDamage = enemyFront->c.attack + randomBonus();
        cout << enemyFront->c.name << " counterattacks " << heroFront->c.name << " for " << enemyDamage << " damage." << endl;
        heroFront->c.hp -= enemyDamage;
        if (heroFront->c.hp < 0) {
            heroFront->c.hp = 0;
        }
        cout << heroFront->c.name << " HP is now " << heroFront->c.hp << endl;
        if (heroFront->c.hp <= 0) {
            cout << heroFront->c.name << " has been defeated" << endl;
            int deadId = heroFront->c.id;
            heroes.deleteById(deadId);
        }

        if (heroes.isEmpty()) {
            cout << "All heroes have fallen" << endl;
            cout << "Enemies won" << endl;
            break;
        }
        roundNum++;
        cout << endl;
    }
}
