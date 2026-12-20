#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_LEVEL = 4;

// Skip List Node
struct Node {
    int key;
    Node* forward[MAX_LEVEL + 1];

    Node(int value) {
        key = value;
        for (int i = 0; i <= MAX_LEVEL; i++)
            forward[i] = nullptr;
    }
};

// Skip List
class SkipList {
    Node* header;
    int level;

    int randomLevel() {
        int lvl = 0;
        while (rand() % 2 && lvl < MAX_LEVEL)
            lvl++;
        return lvl;
    }

public:
    SkipList() {
        header = new Node(-1);
        level = 0;
    }

    void insert(int key) {
        Node* update[MAX_LEVEL + 1];
        Node* current = header;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] &&
                   current->forward[i]->key < key)
                current = current->forward[i];
            update[i] = current;
        }

        current = current->forward[0];

        if (current && current->key == key) {
            cout << "Element already exists.\n";
            return;
        }

        int newLevel = randomLevel();

        if (newLevel > level) {
            for (int i = level + 1; i <= newLevel; i++)
                update[i] = header;
            level = newLevel;
        }

        Node* newNode = new Node(key);

        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }

        cout << "Inserted " << key << " into Skip List.\n";
    }

    void search(int key) {
        Node* current = header;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] &&
                   current->forward[i]->key < key)
                current = current->forward[i];
        }

        current = current->forward[0];

        if (current && current->key == key)
            cout << key << " found in Skip List.\n";
        else
            cout << key << " not found in Skip List.\n";
    }

    void deleteNode(int key) {
        Node* update[MAX_LEVEL + 1];
        Node* current = header;

        for (int i = level; i >= 0; i--) {
            while (current->forward[i] &&
                   current->forward[i]->key < key)
                current = current->forward[i];
            update[i] = current;
        }

        current = current->forward[0];

        if (!current || current->key != key) {
            cout << key << " not found in Skip List.\n";
            return;
        }

        for (int i = 0; i <= level; i++) {
            if (update[i]->forward[i] != current)
                break;
            update[i]->forward[i] = current->forward[i];
        }

        delete current;

        while (level > 0 && header->forward[level] == nullptr)
            level--;

        cout << "Deleted " << key << " from Skip List.\n";
    }

    void display() {
        cout << "Skip List: ";
        Node* current = header->forward[0];

        while (current) {
            cout << current->key << " ";
            current = current->forward[0];
        }
        cout << endl;
    }

    ~SkipList() {
        Node* current = header->forward[0];

        while (current) {
            Node* temp = current;
            current = current->forward[0];
            delete temp;
        }
        delete header;
    }
};

// Binary Search Tree
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int value) {
        key = value;
        left = right = nullptr;
    }
};

class BST {
    BSTNode* root = nullptr;

    BSTNode* insertNode(BSTNode* node, int key) {
        if (!node) return new BSTNode(key);

        if (key < node->key)
            node->left = insertNode(node->left, key);
        else if (key > node->key)
            node->right = insertNode(node->right, key);

        return node;
    }

    bool searchNode(BSTNode* node, int key) {
        if (!node) return false;
        if (node->key == key) return true;

        if (key < node->key)
            return searchNode(node->left, key);

        return searchNode(node->right, key);
    }

    BSTNode* findMin(BSTNode* node) {
        while (node->left)
            node = node->left;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int key) {
        if (!node) return nullptr;

        if (key < node->key)
            node->left = deleteNode(node->left, key);
        else if (key > node->key)
            node->right = deleteNode(node->right, key);
        else {
            if (!node->left) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (!node->right) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }

            BSTNode* temp = findMin(node->right);
            node->key = temp->key;
            node->right = deleteNode(node->right, temp->key);
        }
        return node;
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    void insert(int key) {
        root = insertNode(root, key);
    }

    void search(int key) {
        if (searchNode(root, key))
            cout << key << " found in BST.\n";
        else
            cout << key << " not found in BST.\n";
    }

    void deleteKey(int key) {
        if (!searchNode(root, key)) {
            cout << key << " not found in BST.\n";
            return;
        }
        root = deleteNode(root, key);
        cout << "Deleted " << key << " from BST.\n";
    }

    void display() {
        cout << "BST (Inorder): ";
        inorder(root);
        cout << endl;
    }

    ~BST() {
        destroy(root);
    }
};

// Main Function
int main() {
    srand((unsigned)time(nullptr));

    SkipList sl;
    BST bst;
    int choice, value;

    do {
        cout << "\n===== SKIP LIST AND BST =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Display Skip List\n";
        cout << "5. Display BST\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            sl.insert(value);
            bst.insert(value);
            break;

        case 2:
            cout << "Enter value to search: ";
            cin >> value;
            sl.search(value);
            bst.search(value);
            break;

        case 3:
            cout << "Enter value to delete: ";
            cin >> value;
            sl.deleteNode(value);
            bst.deleteKey(value);
            break;

        case 4:
            sl.display();
            break;

        case 5:
            bst.display();
            break;

        case 6:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}