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

vector<int> iterativePostOrderOneStack(Node *root)
{
    Node *current = root;
    stack<Node *> st;
    vector<int> postorder;

    while (current != NULL || !st.empty())
    {
        if (current != NULL)
        {
            st.push(current);
            current = current->left;
        }
        else
        {
            Node *temp = st.top()->right;
            if (temp == NULL)
            {
                temp = st.top();
                st.pop();
                postorder.push_back(temp->data);
                while (!st.empty() && temp == st.top()->right)
                {
                    temp = st.top();
                    st.pop();
                    postorder.push_back(temp->data);
                }
            }

            else
            {
                current = temp;
            }
        }
    }

    return postorder;
}

int main()
{
    struct Node *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);

    root->left->right = new Node(5);

    vector<int> result = iterativePostOrderOneStack(root);

    for (auto i : result)
    {
        cout << i << " ";
    }

    return 0;
}