#include <iostream>
using namespace std;

template<typename T>
class Node {
public:
    T data;
    Node* left;
    Node* right;
    Node(T val) : data(val), left(nullptr), right(nullptr) {}
};

template<typename T>
class BST {
    private:
    bool search(Node<T>*b,int key){
        while (b) {
            if (key == b->data) return true;
            if (key< b->data)
                b = b->left;
            else
                b= b->right;
        }
        return false;
    }
    int countNode(Node<T>*b){
         if (!b) return 0;
        return 1 + countNodes(b->left) + countNodes(b->right);
    }
    int height(Node<T>*b) {
        if (!b) return 0;
        int leftHeight = height(b->left);
        int rightHeight = height(b->right);
        return max(leftHeight, rightHeight) + 1;
    }
        
public:
    Node<T>* root;
    BST() : root(nullptr) {}

    void insert(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (!root) {
            root = newNode;
            return;
        }

        Node<T>* p = root;
        Node<T>* par = nullptr;

        while (p) {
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

    bool search(T val) {
        Node<T>* p = root;
        while (p) {
            if (val == p->data) return true;
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        return false;
    }

    void Delete(T val) {
        Node<T>* p = root;
        Node<T>* par = nullptr;

        while (p && p->data != val) {
            par = p;
            if (val < p->data) p = p->left;
            else p = p->right;
        }
        if (!p) return;

        if (!p->left || !p->right) {
            Node<T>* child = (p->left) ? p->left : p->right;
            if (!par) root = child; // deleting root
            else if (par->left == p) par->left = child;
            else par->right = child;
            delete p;
        }
        else { 
            Node<T>* tempPar = p;
            Node<T>* temp = p->right;
            while (temp->left) {
                tempPar = temp;
                temp = temp->left;
            }
            p->data = temp->data;
            if (tempPar->left == temp) tempPar->left = temp->right;
            else tempPar->right = temp->right;
            delete temp;
        }
    }

    void inorder(Node<T>* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }
    void Preorder(Node<T>* node) {
        if (!node) return;
        cout << node->data << " ";
        Preorder(node->left);
        Preorder(node->right);
    }
    void Postorder(Node<T>* node) {
        if (!node) return;
        Postorder(node->left);
        Postorder(node->right);
        cout << node->data << " ";
    }
    void Succeccsersor(T val) {
        Node<T>* current = root;
        Node<T>* successor = nullptr;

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
                    Node<T>* temp = current->right;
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
    void Predecessor(T val) {
        Node<T>* current = root;
        Node<T>* predecessor = nullptr;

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
                    Node<T>* temp = current->left;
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
    T minValueNode(Node<T>* node) {
        Node<T>* current = node;
        while (current && current->left)
            current = current->left;
        return current->data;
    }
    T maxValueNode(Node<T>* node) {
        Node<T>* current = node;
        while (current && current->right)
            current = current->right;
        return current->data;
    }
    T getParent(T val) {
        Node<T>* p = root;
        Node<T>* par = nullptr;

        while (p && p->data != val) {
            par = p;
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        if (p && par)
            return par->data;
        throw runtime_error("Parent not found");
    }
    T isinternalNode(T val) {
        Node<T>* p = root;
        while (p) {
            if (val == p->data) {
                if (p->left || p->right)
                    return p->data;
                else
                    throw runtime_error("Node is not internal");
            }
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        throw runtime_error("Node not found");
    }
   // int height(Node<T>* node) {
    //    if (!node) return 0;
      //  int leftHeight = height(node->left);
       // int rightHeight = height(node->right);
       // return max(leftHeight, rightHeight) + 1;
   // }
   int height(){
    return  height(root);
   }
    T isexternalNode(T val) {
        Node<T>* p = root;
        while (p) {
            if (val == p->data) {
                if (!p->left && !p->right)
                    return p->data;
                else
                    throw runtime_error("Node is not external");
            }
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        throw runtime_error("Node not found");
    }
    T findsibling(T val) {
        Node<T>* p = root;
        Node<T>* par = nullptr;

        while (p && p->data != val) {
            par = p;
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        if (p && par) {
            if (par->left && par->left->data == val && par->right)
                return par->right->data;
            else if (par->right && par->right->data == val && par->left)
                return par->left->data;
            else
                throw runtime_error("Sibling not found");
        }
        throw runtime_error("Node not found");
    }
    int countNodes() {
     return    count(root);
    }
    void DisplayDescendants(T val) {
        Node<T>* p = root;
        while (p) {
            if (val == p->data) {
                cout << "Descendants of " << val << ": ";
                displayHelper(p);
                cout << endl;
                return;
            }
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }
        cout << "Node not found" << endl;
    }
    void displayAscendents(T val) {
        Node<T>* p = root;
        Node<T>* par = nullptr;
        bool found = false;

        while (p) {
            if (val == p->data) {
                found = true;
                break;
            }
            par = p;
            if (val < p->data)
                p = p->left;
            else
                p = p->right;
        }

        if (found) {
            cout << "Ascendants of " << val << ": ";
            while (par) {
                cout << par->data << " ";
                Node<T>* temp = root;
                Node<T>* tempPar = nullptr;
                while (temp && temp->data != par->data) {
                    tempPar = temp;
                    if (par->data < temp->data)
                        temp = temp->left;
                    else
                        temp = temp->right;
                }
                par = tempPar;
            }
            cout << endl;
        } else {
            cout << "Node not found" << endl;
        }
    }
    T reverseTree(Node<T>* node) {
        if (!node) return T();
        swap(node->left, node->right);
        reverseTree(node->left);
        reverseTree(node->right);
        return node->data;
    }
    void displayParenthesized(Node<T>* node) {
        if (!node) return;
        cout << node->data;
        if (node->left || node->right) {
            cout << "(";
            displayParenthesized(node->left);
            cout << ",";
            displayParenthesized(node->right);
            cout << ")";
        }
    }
    ~BST() {
        destroyTree(root);
    }
   /* BST<T> operator=(const BST<T>& other) {
        if (this != &other) {
            destroyTree(root);
            root = copyTree(other.root);
        }
        return *this;
    }*/
   // BST(const BST<T>& other) {
    //    root = copyTree(other.root);
   // }
    void destroyTree(Node<T>* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }
    void copytree(Node<T>*& thisNode, Node<T>* otherNode) {
        if (otherNode) {
            thisNode = new Node<T>(otherNode->data);
            copytree(thisNode->left, otherNode->left);
            copytree(thisNode->right, otherNode->right);
        } else {
            thisNode = nullptr;
        }
    }
    void displayHelper(Node<T>* node) {
        if (!node) return;
        if (node->left) {
            cout << node->left->data << " ";
            displayHelper(node->left);
        }
        if (node->right) {
            cout << node->right->data << " ";
            displayHelper(node->right);
        }
    }

    void display() {
        displayHelper(root);
    }

};

int main() {
    BST<string> tree;
    tree.insert("A");
    tree.insert("B");
    tree.insert("C");
    tree.insert("D");
    tree.insert("E");

    cout << "Inorder traversal: ";
    tree.inorder(tree.root);
    cout << endl;

    cout << "Searching for 7: " << tree.search("G") << endl;
    cout << "Searching for 20: " << tree.search("B") << endl;

    tree.Delete("C");
    cout << "Inorder traversal after deleting 5: ";
    tree.inorder(tree.root);
    tree.Postorder(tree.root);
    tree.Preorder(tree.root);
    tree.Succeccsersor("B");
    tree.Predecessor("D");
    cout << endl;
    cout<< "Min value node: " << tree.minValueNode(tree.root) << endl;
    cout<< "Max value node: " << tree.maxValueNode(tree.root) << endl;
    tree.DisplayDescendants("A");
    tree.displayAscendents("E");
    cout << "Height of tree: " << tree.height() << endl;
    tree.reverseTree(tree.root);
    cout << "Inorder traversal after reversing: ";
    tree.inorder(tree.root);
    cout << endl;
    cout << "Parenthesized display: ";
    tree.displayParenthesized(tree.root);
    cout << endl;
    cout << "Inorder traversal of copied tree: ";
    BST<string> copiedTree;
    copiedTree.copytree(copiedTree.root, tree.root);
    copiedTree.inorder(copiedTree.root);
    cout << endl;
    return 0;
}
