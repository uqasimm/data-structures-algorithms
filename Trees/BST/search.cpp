#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int value)
    {
        data = value;
        left = right = NULL;
    }
};

bool searchInBSTRecursive(Node *root, int x)
{
    if (root == NULL)
    {
        return false;
    }

    if (root->data == x)
    {
        return true;
    }

    if (root->data > x)
    {
        // search in left part
        return searchInBSTRecursive(root->left, x);
    }
    else
    {
        // search in right part
        return searchInBSTRecursive(root->right, x);
    }
}

Node *insertIntoBST(Node *&root, int d)
{
    // base case
    if (root == NULL)
    {
        root = new Node(d);
        return root;
    }

    if (d > root->data)
    {
        // right side of root
        root->right = insertIntoBST(root->right, d);
    }
    else
    {
        // left side of root
        root->left = insertIntoBST(root->left, d);
    }

    return root;
}

void takeInput(Node *&root)
{
    int input;
    cin >> input;

    while (input != -1)
    {
        root = insertIntoBST(root, input);
        cin >> input;
    }
}

bool searchInBSTIterative(Node *root, int x)
{
    Node* temp = root;
    while (temp != NULL)
    {
        if (temp->data == x)
        {
            return true;
        }

        if (temp->data > x)
        {
            temp = temp->left;
        }

        else
        {
            temp = temp->right;
        }    
    }

    return false;
}

int main()
{
    Node *root = NULL;
    cout << "Enter Data to Create BST: ";
    takeInput(root);

    // Input: 8 3 10 1 6 14 4 7 13 -1

    bool isPresentRecursive = searchInBSTRecursive(root, 20);
    cout << isPresentRecursive << endl;

    bool isPresentIterative = searchInBSTRecursive(root, 20);
    cout << isPresentIterative << endl;

    return 0;
}