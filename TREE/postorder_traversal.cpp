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
Node *buildTree(vector<int> order)
{
    indx++;
    if (order[indx] == -1) // base case
    {
        return NULL;
    }
    Node *root = new Node(order[indx]); // root found
    root->left = buildTree(order);      // for left
    root->right = buildTree(order);     // for right
    return root;
}
void postorder(Node *root)
{
    if (root == NULL) // base case
    {
        return;
    }
    postorder(root->left);     // for left node
    postorder(root->right);    // for right node
    cout << root->data << " "; // for root value
}
int main()
{
    vector<int> order = {3, 4, -1, -1, 5, 6, -1, -1, 2, -1, -1}; // preorder array
    Node *root = buildTree(order);
    postorder(root); // left->right->root
    cout << endl;
    return 0;
}