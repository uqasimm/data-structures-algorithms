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

Node *minimumInBST(Node *root)
{
    Node *temp = root;
    while (temp->left != NULL)
    {
        temp = temp->left;
    }

    return temp;
}

Node *maximumInBST(Node *root)
{
    Node *temp = root;
    while (temp->right != NULL)
    {
        temp = temp->right;
    }

    return temp;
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

    Node* min = minimumInBST(root);
    cout << "Minimum: " << min->data << endl;

    Node* max = maximumInBST(root);
    cout << "Maximum: " << max->data << endl;

    return 0;
}