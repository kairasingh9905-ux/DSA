#include <iostream>
#include <vector>
using namespace std;
class Node
{
public:
    int data;
    Node *left;
    Node *right;
    Node(int val)
    {
        data = val;
        left = NULL;
        right = NULL;
    }
};
int indx = -1;
Node *buildTree(vector<int> preorder)
{
    indx++;
    if (preorder[indx] == -1)
    {
        return NULL;
    }
    Node *root = new Node(preorder[indx]);
    root->left = buildTree(preorder);
    root->right = buildTree(preorder);
    return root;
}
bool isLeaf(Node *root) // to check leaf node
{
    return root->left == NULL && root->right == NULL;
}
void addLeftBoundary(Node *root, vector<int> &res) // to add left boundary
{
    Node *curr = root->left;
    while (curr)
    {
        if (!isLeaf(curr))
        {
            res.push_back(curr->data);
        }
        if (curr->left)
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }
}
void addRightBoundary(Node *root, vector<int> &res) // to add right boundary
{
    Node *curr = root->right;
    vector<int> temp;
    while (curr)
    {
        if (!isLeaf(curr))
        {
            temp.push_back(curr->data);
        }
        if (curr->right)
        {
            curr = curr->right;
        }
        else
        {
            curr = curr->left;
        }
    }
    for (int i = temp.size() - 1; i >= 0; i--)
    {
        res.push_back(temp[i]);
    }
}

void addLeaf(Node *root, vector<int> &res) // to add leaf node through inorder_traversal
{
    if (isLeaf(root))
    {
        res.push_back(root->data);
        return;
    }
    if (root->left)
    {
        addLeaf(root->left, res);
    }
    if (root->right)
    {
        addLeaf(root->right, res);
    }
}
vector<int> printBoundary(Node *root) // root->left->leaf nodes->right
{
    vector<int> res;
    if (!root)
    {
        return res;
    }
    if (!isLeaf(root))
    {
        res.push_back(root->data);
    }
    addLeftBoundary(root, res);
    addLeaf(root, res);
    addRightBoundary(root, res);
    return res;
}

int main()
{
    vector<int> preorder = {1, 2, 3, -1, 4, 5, -1, -1, 6, -1, -1, -1, 7, -1, 8, 9, 10, -1, -1, 11, -1, -1, -1};
    Node *root = buildTree(preorder);
    vector<int> res = printBoundary(root);
    for (int i = 0; i < res.size(); i++)
    {
        cout << res[i] << " ";
    }
    return 0;
}