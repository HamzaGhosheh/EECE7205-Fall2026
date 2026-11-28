// Michael Choi, Amy Ziccarello, Hamza Ghosheh

// Pseudocode: DELETE_NODE (node, key)
//1: if node = NULL then print ("tree is empty")
//2: if key< node.key then node.left<-delete(node.left, key)
//3: else if key> node.key then node.right<-delete(node.right,key)
//4: else
//5:  if node.left = NULL then return node.right
//6:  if node.right = NULL then return node.left
//7:  suc<-node.right
//8:  while suc.left = NULL do suc <-suc.left
//9:  node.key<- suc.key
//10: node.right<- delete(node.right,suc.key)
//11: return node 

//Complexity: O(h) Best case: O(logn) Worst case: O(n) depending on insertion sorting 

#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* left;
    Node* right;

    Node(int value)
    {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

void printInorder(Node* root)
{
    if (!root)
    {
        return;
    }
    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}

Node* insertBST(Node* root, int value)
{
    if (root == nullptr)
    {
        Node* newNode = new Node(value);
        newNode->data = value;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (value < root->data)
    {
        root->left = insertBST(root->left, value);
    }
    else
    {
        root->right = insertBST(root->right, value);
    }

    return root;
}

Node* deleteNode(Node* root, int key)
{
    if (root == nullptr)
    {
        return nullptr;
    }

    if (key < root->data)
    {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data)
    {
        root->right = deleteNode(root->right, key);
    }
    else
    {
        // Case 1 and 2: 0 or 1 child;
        if (root->left == nullptr)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        if (root->right == nullptr)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // Case 3: 2 children
        Node*temp = root->right;

        while (temp->left != nullptr)
        {
            temp = temp->left;
        }
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}



int main()
{
    int arr[] = {40, 20, 60, 10, 30, 50, 70};
    int n = sizeof(arr) / sizeof(arr[0]);
    Node* root = nullptr;
    cout << "Input :";
    for (int i = 0; i < n; i++)
    {
        root = insertBST(root, arr[i]);
    }
    cout << "\nBefore deletion: ";
    printInorder(root);
    cout << "\nAfter deletion: ";
    deleteNode(root, 40);
    deleteNode(root, 10);
    deleteNode(root, 55);
    printInorder(root);
    cout << endl;
}