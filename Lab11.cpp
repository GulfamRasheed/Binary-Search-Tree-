#include<iostream>
using namespace std;

class StudentNode {  
public:    
int rollNo;     
string name;    
double cgpa;    
StudentNode* left;  
StudentNode* right; 
StudentNode(int rl,string nm,double gpa) {
    rollNo=rl;
    name=nm;
    cgpa=gpa;
    left=0;
    right=0;
}
};   
class StudentBST { 
    private:
    void inorderHelper(StudentNode*p){
            if (p != 0) {
        inorderHelper(p->left);
        cout << p->rollNo << " ";
        inorderHelper(p->right);
            }
        }
      void destroyTree(StudentNode* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }    
public:
StudentNode* root;  
 
StudentBST(){
    root=nullptr;
    root->rollNo=0;
    root->name=" ";
    root->cgpa=0;
    root->left=0;
    root->right=0;

} 

    bool insert(int rollno,string name, double cgpa){
       StudentNode*newNode=new StudentNode(rollno,name,cgpa);
        if(root==0){
            root=newNode;
        }
        else{
            StudentNode*current=root;
            StudentNode*parent=0;
            while(current!=0)
            {  
                parent = current;
                if(rollno==current->rollNo){
                    return;
                }  
                
            if (rollno< current->rollNo) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
             if (rollno < parent->rollNo) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        }
    }    
    bool search(int val){
        StudentNode*p = root;
        while (p != 0) {
            if (val == p->rollNo)
                return true;
            else if (val < p->rollNo)
                p = p->left;
            else
                p = p->right;
        }
        return false;
    }
    bool Delete(int rl) {
       StudentNode*p = root;
        StudentNode*par = 0;

        while (p && p->rollNo!= rl) {
            par = p;
            if (rl < p->rollNo) p = p->left;
            else p = p->right;
        }
        if (!p) return;

        if (!p->left || !p->right) {
            StudentNode *child = (p->left) ? p->left : p->right;
            if (!par) root = child;
            else if (par->left == p) par->left = child;
            else par->right = child;
            delete p;
        }
        else { 
            StudentNode *tempPar = p;
            StudentNode* temp = p->right;
            while (temp->left) {
                tempPar = temp;
                temp = temp->left;
            }
            p->rollNo = temp->rollNo;
            if (tempPar->left == temp) {
                tempPar->left = temp->right;
            }
            else tempPar->right = temp->right;
            delete temp;
        }
    }
    void destroy(){
        destroyTree(root);
    }

   /* bool remove(int rl) {
       StudentNode*p = root;
        StudentNode*par = 0;

        while (p && p->rollNo!= rl) {
            par = p;
            if (rl < p->rollNo) p = p->left;
            else p = p->right;
        }
        if (!p) return;

        if (!p->left || !p->right) {
            StudentNode *child = (p->left) ? p->left : p->right;
            if (!par) root = child;
            else if (par->left == p) par->left = child;
            else par->right = child;
            delete p;
        }
        else { 
            StudentNode *tempPar = p;
            StudentNode* temp = p->right;
            while (temp->left) {
                tempPar = temp;
                temp = temp->left;
            }
            p->rollNo = temp->rollNo;
            if (tempPar->left == temp) {
                tempPar->left = temp->right;
            }
            else tempPar->right = temp->right;
            delete temp;
        }
    }
    */
    void inorder(){
        inorderHelper(root);
        cout<<endl;
    }
    
    
}; 
int main(){
    StudentBST tree;
    tree.insert(101,"Alice",3.5);
    tree.insert(102,"Bob",3.7);
    tree.insert(103,"Charlie",3.8);

    cout << "Inorder traversal: ";
    tree.inorder();

    cout << "Searching for roll number 102: " << tree.search(102) << endl;
    cout << "Searching for roll number 105: " << tree.search(105) << endl;

    tree.remove(102);
    cout << "Inorder traversal after deleting roll number 102: ";
    tree.inorder();

    return 0;
}
