#include<iostream>
#include<vector>
#include<string>
#include<sstream>
#include<stack>

class Node{
private:
    int data;
    Node* left;
    Node* right;
public:
    Node(int d,Node* l=nullptr,Node* r=nullptr):data(d),left(l),right(r){}
    int Data()const{return data;}
    Node* Left()const{return left;}
    Node* Right()const{return right;}
    void SetData(int d){data=d;}
    void SetLeft(Node* l){left=l;}
    void SetRight(Node* r){right=r;}
};

class BST{
private:
    Node* root;
public:
    BST(Node* r=nullptr):root(r){}
    void Insert(int d){
        Node* p=root;
        Node* fa=nullptr;
        while(p!=nullptr && p->Data()!=d){
            fa=p;
            if(p->Data()>d){
                p=p->Left();
            }
            else{
                p=p->Right();
            }
        }
        Node* newnode=new Node(d);
        if(fa==nullptr){
            root=newnode;
        }
        else{
            if(fa->Data()>d){
                fa->SetLeft(newnode);
            }
            else{
                fa->SetRight(newnode);
            }
        }
    }
    Node* LCA(int d1,int d2){
        Node* p=root;
        while(p!=nullptr){
            if(d1<p->Data() && d2<p->Data()){
                p=p->Left();
            }
            else if(d1>p->Data() && d2>p->Data()){
                p=p->Right();
            }
            else break;
        }
        return p;
    }
    void Inorder()const{
        std::stack<Node*> s;
        Node* p=root;
        while(p!=nullptr || !s.empty()){
            while(p!=nullptr){
                s.push(p);
                p=p->Left();
            }
            p=s.top();
            s.pop();
            std::cout << p->Data() << " ";
            p=p->Right();
        }
        std::cout << "\n";
    }
};

int main(){
    std::string input;
    std::getline(std::cin,input);
    std::vector<int> arr;
    std::string element;
    std::stringstream ss(input);
    while(std::getline(ss,element,' ')){
        arr.push_back(std::stoi(element));
    }
    BST tree;
    for(int& x:arr){
        tree.Insert(x);
    }
    int d1,d2;
    std::cin >> d1 >> d2;
    std::cout << tree.LCA(d1,d2)->Data() << "\n";
    //tree.Inorder();
    return 0;
}