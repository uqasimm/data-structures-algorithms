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

Node *minimumNode(Node *root)
{
    Node *temp = root;
    while (temp->left != NULL)
    {
        temp = temp->left;
    }
    return temp;
}

Node *maximumNode(Node *root)
{
    Node *temp = root;
    while (temp->right != NULL)
    {
        temp = temp->right;
    }
    return temp;
}

Node *deleteFromBST(Node *root, int val)
{
    // base case
    if (root == NULL)
    {
        return root;
    }

    if (root->data == val)
    {
        // 0 Child
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }

        // 1 Child

        // One Left Child
        if (root->left != NULL && root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        // One Right Child
        if (root->left == NULL && root->right != NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }

        // 2 Children
        if (root->left != NULL && root->right != NULL)
        {
            int minimum = minimumNode(root->right)->data;
            root->data = minimum;
            root->right = deleteFromBST(root->right, minimum);
            return root;
        }
    }

    else if (root->data > val)
    {
        root->left = deleteFromBST(root->left, val);
        return root;
    }

    else
    {
        root->right = deleteFromBST(root->right, val);
        return root;
    }
}

vector<vector<int>> BFS(Node *root)
{
    vector<vector<int>> ans;
    if (root == NULL)
    {
        return ans;
    }
    queue<Node *> temp;
    temp.push(root);

    while (!temp.empty())
    {
        int size = temp.size();
        vector<int> level;
        for (int i = 0; i < size; i++)
        {
            Node *node = temp.front();
            temp.pop();
            if (node->left != NULL)
            {
                temp.push(node->left);
            }

            if (node->right != NULL)
            {
                temp.push(node->right);
            }
            level.push_back(node->data);
        }
        ans.push_back(level);
    }

    return ans;
}

int main()
{
    Node *root = NULL;
    cout << "Enter Data to Create BST: ";
    takeInput(root);

    vector<vector<int>> result = BFS(root);

    for (const auto &level : result)
    {
        for (int value : level)
        {
            cout << value << " ";
        }
        cout << "\n";
    }

    root = deleteFromBST(root, 10);

    cout << "After Deletion" << endl;

    result = BFS(root);

    for (const auto &level : result)
    {
        for (int value : level)
        {
            cout << value << " ";
        }
        cout << "\n";
    }

    return 0;
}