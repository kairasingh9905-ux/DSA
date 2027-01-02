#include <iostream>
#include <vector>
#include <map>
#include <queue>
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
vector<int> bottomView(Node *root)
{
    vector<int> ans;
    if (root == NULL)
    {
        return ans;
    }
    map<int, int> mpp;          // map
    queue<pair<Node *, int>> q; // queue
    q.push({root, 0});          // added in queue
    while (!q.empty())
    {
        auto it = q.front(); // adding in queue
        q.pop();             // removing the last
        Node *node = it.first;
        int line = it.second;
        mpp[line] = node->data;
        if (node->left != NULL)
        {
            q.push({node->left, line - 1});
        }
        if (node->right != NULL)
        {
            q.push({node->right, line + 1});
        }
    }
    for (auto it : mpp)
    {
        ans.push_back(it.second);
    }
    return ans;
}
int main()
{
    vector<int> preorder = {1, 2, 4, -1, -1, 5, 8, -1, -1, 9, -1, -1, 3, 6, -1, -1, 7, -1, -1}; // if at the same level right tree node will be taken // 48697
    Node *root = buildTree(preorder);
    vector<int> res = bottomView(root);
    for (int x : res)
    {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}
