
#ifndef AIRPORTBST_H
#define AIRPORTBST_H

#include "Airport.h"
#include <string>
using namespace std;

class AirportBST {
private:
    struct Node {
        Airport airport;
        Node* left;
        Node* right;

        Node(Airport a) {
            airport = a;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int nodeCount;

    int heightHelper(Node* node);
    int depthSumHelper(Node* node, int depth);
    void inorderHelper(Node* node);
    void clearHelper(Node* node);

public:
    AirportBST();
    ~AirportBST();

    bool insert(Airport airport);
    bool find(string code);
    int height();
    double averageDepth();
    int size();
    void inorder();
};

#endif
