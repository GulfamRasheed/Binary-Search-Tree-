#include <iostream>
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


class BST {
private:
bool search(Node*b,int key){
        while (b) {
            if (key == b->data) return true;
            if (key< b->data)
                b = b->left;
            else
                b= b->right;
        }
        return false;
    }
    int countNode(Node*b){
         if (!b) return 0;
        return 1 + countNode(b->left) + countNode(b->right);
    }
    int height(Node*b) {
        if (!b) return 0;
        int leftHeight = height(b->left);
        int rightHeight = height(b->right);
        return max(leftHeight, rightHeight) + 1;
    }
public:
    Node* root;

    BST() {
        root = nullptr;
    }

    void insert(int val) {
        Node* newNode = new Node(val);
        if (!root) {
            root = newNode;
            return;
        }

        Node* p = root;
        Node* par = nullptr;

        while (p != nullptr) {
            par = p;
            if (val < p->data)
                p = p->left;
            else if (val > p->data)
                p = p->right;
            else { 
                delete newNode;
                return;
            }
        }

        if (val < par->data)
            par->left = newNode;
        else
            par->right = newNode;
    }

    bool search(int val) {
        Node* p = root;
        while (p != nullptr) {
            if (val == p->data)
                return true;
            else if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        return false;
    }
    int height(){
    height();
   }
   int count(){
    count();
   }

    void Delete(int val) {
        Node* p = root;
        Node* par = nullptr;

        while (p != nullptr && p->data != val) {
            par = p;
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        if (!p) return;

        // Node with 0 or 1 child
        if (!p->left || !p->right) {
            Node* child = (p->left) ? p->left : p->right;
            if (!par) root = child; // deleting root
            else if (par->left == p) par->left = child;
            else par->right = child;
            delete p;
        }
        else { // Node with 2 children
            Node* tempPar = p;
            Node* temp = p->right;
            while (temp->left != nullptr) {
                tempPar = temp;
                temp = temp->left;
            }
            p->data = temp->data;
            if (tempPar->left == temp)
                tempPar->left = temp->right;
            else
                tempPar->right = temp->right;
            delete temp;
        }
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }
    void Preorder(Node* node) {
        if (!node) return;
        cout << node->data << " ";
        Preorder(node->left);
        Preorder(node->right);
    }
    void Postorder(Node* node) {
        if (!node) return;
        Postorder(node->left);
        Postorder(node->right);
        cout << node->data << " ";
    }
    void Succeccsersor(int val) {
        Node* current = root;
        Node* successor = nullptr;

        while (current) {
            if (val < current->data) {
                successor = current;
                current = current->left;
            }
            else if (val > current->data) {
                current = current->right;
            }
            else {
                if (current->right) {
                    Node* temp = current->right;
                    while (temp->left) {
                        temp = temp->left;
                    }
                    successor = temp;
                }
                break;
            }
        }

        if (successor)
            cout << "Successor of " << val << " is " << successor->data << endl;
        else
            cout << "No Successor for " << val << endl;
    }
    void Predecessor(int val) {
        Node* current = root;
        Node* predecessor = nullptr;

        while (current) {
            if (val > current->data) {
                predecessor = current;
                current = current->right;
            }
            else if (val < current->data) {
                current = current->left;
            }
            else {
                if (current->left) {
                    Node* temp = current->left;
                    while (temp->right) {
                        temp = temp->right;
                    }
                    predecessor = temp;
                }
                break;
            }
        }

        if (predecessor)
            cout << "Predecessor of " << val << " is " << predecessor->data << endl;
        else
            cout << "No Predecessor for " << val << endl;
    }
    int  minValueNode(Node* node) {
        Node* current = node;
        while (current && current->left)
            current = current->left;
        return current->data;
    }
    int maxValueNode(Node* node) {
        Node* current = node;
        while (current && current->right)
            current = current->right;
        return current->data;
    }
   
};
int main() {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);
    tree.insert(7);

    cout << "Inorder traversal: ";
    tree.inorder(tree.root);
    cout << endl;

    cout << "Searching for 7: " << tree.search(7) << endl;
    cout << "Searching for 20: " << tree.search(20) << endl;

    tree.Delete(5);
    cout << "Inorder traversal after deleting 5: ";
    tree.inorder(tree.root);
    cout << endl;

    tree.Delete(10); 
    cout << "Inorder traversal after deleting 10 (root): ";
    tree.inorder(tree.root);
    cout << endl;
    tree.Postorder(tree.root);
    tree.Preorder(tree.root);

    tree.Succeccsersor(7);
    tree.Predecessor(3);
    cout << endl;
    cout<< "Min value node: " << tree.minValueNode(tree.root) << endl;
    cout<< "Max value node: " << tree.maxValueNode(tree.root) << endl;
    cout << "Height of tree: " << tree.height() << endl;
    cout<<"count of tree is "<<tree.count()<<endl;
    cout<<endl;
    return 0;
}
