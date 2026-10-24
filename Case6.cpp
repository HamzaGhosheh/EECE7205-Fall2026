
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

void printInorder(Node* node) {
    if (node == nullptr) return;

    printInorder(node->left);
    cout << node->data << " ";
    printInorder(node->right);
}

Node* deleteNode(Node* root, int key) {
    // Case 5
    if (root == nullptr) {
        return nullptr;
    }

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }

    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }

    else {
        // Case 2
        if (root->left == nullptr) {
            Node* child = root->right;
            delete root;
            return child;
        }
        // Case 3
        else if (root->right == nullptr) {
            Node* child = root->left;
            delete root;
            return child;
        }
        // Case 4
        else {
            Node* succ = root->right;

            while (succ->left != nullptr) {
                succ = succ->left;
            }

            root->data = succ->data;

            root->right = deleteNode(root->right, succ->data);
        }
    }
    // Case 1
    return root;
}

void freeTree(Node* node) {
    if (node == nullptr) return;

    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

int main() {
    Node* root = new Node(40);
    root->left = new Node(20);
    root->right = new Node(60);
    root->left->left = new Node(10);
    root->left->right = new Node(30);
    root->right->left = new Node(50);
    root->right->right = new Node(70);

    cout << "Original Tree: ";
    printInorder(root);
    cout << endl;

    root = deleteNode(root, 40);
    cout << "After deleting 40: ";
    printInorder(root);
    cout << endl;

    root = deleteNode(root, 10);
    cout << "After deleting 10: ";
    printInorder(root);
    cout << endl;

    root = deleteNode(root, 60);
    cout << "After deleting 60: ";
    printInorder(root);
    cout << endl;

    root = deleteNode(root, 25);
    cout << "After deleting 25: ";
    printInorder(root);
    cout << endl;

    freeTree(root);

    return 0;
}