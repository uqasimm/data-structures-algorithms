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

vector<vector<int>> BFS(Node *root)
{
    vector<vector<int>> ans;
    if (root == NULL)
    {
        return ans;
    }
    queue<Node*> temp;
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
    struct Node *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);

    root->left->right = new Node(5);

    vector<vector<int>> result = BFS(root);

    for (const auto& level : result)
    {
        for (int value : level)
        {
            cout << value << " ";
        }
        cout << "\n";
    }

    return 0;
}