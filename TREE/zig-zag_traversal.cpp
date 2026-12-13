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
vector<vector<int>> zigzag(Node *root)
{
    vector<vector<int>> result;
    if (root == NULL)
    {
        return result;
    }
    queue<Node *> nodesQueue; // made the queue
    nodesQueue.push(root);
    bool lefttoright = true;
    while (!nodesQueue.empty())
    {
        int size = nodesQueue.size();
        vector<int> row(size); // rows in the queue
        for (int i = 0; i < size; i++)
        {
            Node *p = nodesQueue.front(); // values
            nodesQueue.pop();
            int indx = (lefttoright) ? i : size - 1 - i; // to fill the values like left to right or right to left
            row[indx] = p->data;
            if (p->left)
            {
                nodesQueue.push(p->left);
            }
            if (p->right)
            {
                nodesQueue.push(p->right);
            }
        }
        lefttoright = !lefttoright;
        result.push_back(row); // putiing value in row
    }
    return result;
}
int main()
{
    vector<int> preorder = {1, 2, 4, -1, -1, 5, -1, -1, 3, 6, -1, -1, -1};
    Node *root = buildTree(preorder);
    vector<vector<int>> ans = zigzag(root);
    for (auto &val : ans)
    {
        for (int x : val)
        {
            cout << x;
        }
        cout << endl;
    }
}