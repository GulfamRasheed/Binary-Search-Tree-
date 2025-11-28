
#include <iostream>
#include<vector>
#include<stack>
#include<climits>
using namespace std;


class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};
Node* constructBst(int preorder[], int& index, int key, int min, int max, int n) {
    if (index >= n) return nullptr;

    Node* root = nullptr;

    if (key > min && key < max) {
        root = new Node(key);
        index = index + 1;

        if (index < n) {
            root->left = constructBst(preorder, index, preorder[index], min, key, n);
        }
        if (index < n) {
            root->right = constructBst(preorder, index, preorder[index], key, max, n);
        }
    }
    return root;
}
void printpreorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    printpreorder(root->left);
    printpreorder(root->right);
}
bool isBSTUtil(Node* node, int min, int max) {
    if (node == nullptr)
        return true;
    if (node->data <= min || node->data >= max)
        return false;
    return isBSTUtil(node->left, min, node->data) &&
           isBSTUtil(node->right, node->data, max);
}
Node* sortedArrayToBST(int arr[], int start, int end) {
    if (start > end)
        return nullptr;

    int mid = start + (end - start) / 2;
    Node* node = new Node(arr[mid]);

    node->left = sortedArrayToBST(arr, start, mid - 1);
    node->right = sortedArrayToBST(arr, mid + 1, end);

    return node;
}
vector<Node*> constructTree(int start,int end){
    vector<Node*> trees;
    if(start>end){
        trees.push_back(nullptr);
        return trees;
    }
    for(int i=start;i<=end;i++){
        vector<Node*> leftSubtrees=constructTree(start,i-1);
        vector<Node*> rightSubtrees=constructTree(i+1,end);
        for (int j = 0; j < leftSubtrees.size(); j++) {
            Node* left = leftSubtrees[j];
            for (int k = 0; k < rightSubtrees.size(); k++) {
                Node* right = rightSubtrees[k];
                Node* node = new Node(i);
                node->left = left;
                node->right = right;
                trees.push_back(node);
            }
        }
    }
    return trees;

}

int main() {
    vector<Node*> allTrees=constructTree(1,3);
    for(int i=0; i<allTrees.size(); i++){
        cout<<"Tree "<<i+1<<": ";
        printpreorder(allTrees[i]);
        cout<<endl;
    }
    
    int preorder[] = {10, 5, 1, 7, 40, 50};
    int n= sizeof(preorder) / sizeof(preorder[0]);
    int index = 0;
    Node* root = constructBst(preorder, index, preorder[0], INT_MIN, INT_MAX, n);
    printpreorder(root);
    cout << endl;
    cout << "Is BST: " << isBSTUtil(root, INT_MIN, INT_MAX) << endl;
    cout<<endl;
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    int size = sizeof(arr) / sizeof(arr[0]);
    Node* bstRoot = sortedArrayToBST(arr, 0, size - 1);
    printpreorder(bstRoot);
    cout << endl;
    return 0;
}