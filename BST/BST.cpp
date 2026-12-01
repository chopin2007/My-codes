#include<iostream>
#include<vector>
#include<stack>
#include<sstream>
#include<string>

class Node{
private:
    int val_;
    Node* lchild_;
    Node* rchild_;
public:
    Node(int v,Node* l=nullptr,Node* r=nullptr):val_(v),lchild_(l),rchild_(r){}
    int Value()const{return val_;}
    Node* Lchild()const{return lchild_;}
    Node* Rchild()const{return rchild_;}
    void SetValue(int v){val_=v;}
    void SetLchild(Node* l){lchild_=l;}
    void SetRchild(Node* r){rchild_=r;}
};

class BST{
private:
    Node* root_;
public:
    BST(Node* r=nullptr):root_(r){}
    Node* Search(int v)const{
        Node* p=root_;
        while(p!=nullptr && p->Value()!=v){
            if(v>p->Value()){
                p=p->Rchild();
            }
            else{
                 p=p->Lchild();
            }
        }
        return p;
    }
    void Insert(int v){
        Node* p=root_;
        Node* fa=nullptr;
        while(p!=nullptr){
            fa=p;
            if(v>p->Value()){
                p=p->Rchild();
            }
            else{
                p=p->Lchild();
            }
        }
        Node* newNode=new Node(v);
        if(fa==nullptr){
            root_=newNode;
        }
        else{
            if(v>fa->Value()){
                fa->SetRchild(newNode);
            }
            else{
                fa->SetLchild(newNode);
            }
        }
    }
    void InOrder()const{
        std::stack<Node*> s;
        Node*p=root_;
        while(p!=nullptr || !s.empty()){
            while(p!=nullptr){
                s.push(p);
                p=p->Lchild();
            }
            p=s.top();
            s.pop();
            std::cout << p->Value() << " ";
            p=p->Rchild();
        }
        std::cout << '\n';
    }
};

int main(){
    std::string input;
    std::getline(std::cin,input);
    std::vector<int> arr;
    std::stringstream ss(input);
    std::string element;
    while(std::getline(ss,element,' ')){
        arr.push_back(std::stoi(element));
    }
    BST tree;
    for(int& x:arr){
        tree.Insert(x);
    }
    tree.InOrder();
    return 0;
}