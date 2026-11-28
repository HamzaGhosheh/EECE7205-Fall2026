
#include "AirportBST.h"
#include <iostream>
#include <algorithm>
using namespace std;

AirportBST::AirportBST() {
    root = nullptr;
    nodeCount = 0;
}

AirportBST::~AirportBST() {
    clearHelper(root);
}

void AirportBST::clearHelper(Node* node) {
    if (node == nullptr)
        return;

    clearHelper(node->left);
    clearHelper(node->right);
    delete node;
}

bool AirportBST::insert(Airport airport) {
    Node* newNode = new Node(airport);

    if (root == nullptr) {
        root = newNode;
        nodeCount++;
        return true;
    }

    Node* current = root;

    while (current != nullptr) {
        if (airport.code == current->airport.code) {
            delete newNode;
            return false;
        }

        if (airport.code < current->airport.code) {
            if (current->left == nullptr) {
                current->left = newNode;
                nodeCount++;
                return true;
            }
            current = current->left;
        }
        else {
            if (current->right == nullptr) {
                current->right = newNode;
                nodeCount++;
                return true;
            }
            current = current->right;
        }
    }

    delete newNode;
    return false;
}

bool AirportBST::find(string code) {
    Node* current = root;
    int comparisons = 0;

    while (current != nullptr) {
        comparisons++;
        cout << current->airport.code;

        if (code == current->airport.code) {
            cout << endl;
            cout << "Found: " << current->airport.name
                 << ", " << current->airport.city
                 << ", " << current->airport.country << endl;
            cout << "Comparisons: " << comparisons << endl;
            return true;
        }

        cout << " -> ";

        if (code < current->airport.code)
            current = current->left;
        else
            current = current->right;
    }

    cout << "NULL" << endl;
    cout << "Airport not found." << endl;
    cout << "Comparisons: " << comparisons << endl;

    return false;
}

int AirportBST::heightHelper(Node* node) {
    if (node == nullptr)
        return -1;

    return 1 + max(heightHelper(node->left),
                   heightHelper(node->right));
}

int AirportBST::height() {
    return heightHelper(root);
}

int AirportBST::depthSumHelper(Node* node, int depth) {
    if (node == nullptr)
        return 0;

    return depth
         + depthSumHelper(node->left, depth + 1)
         + depthSumHelper(node->right, depth + 1);
}

double AirportBST::averageDepth() {
    if (nodeCount == 0)
        return 0;

    return static_cast<double>(
        depthSumHelper(root, 0)
    ) / nodeCount;
}

int AirportBST::size() {
    return nodeCount;
}

void AirportBST::inorderHelper(Node* node) {
    if (node == nullptr)
        return;

    inorderHelper(node->left);
    cout << node->airport.code << " "
         << node->airport.name << endl;
    inorderHelper(node->right);
}

void AirportBST::inorder() {
    inorderHelper(root);
}