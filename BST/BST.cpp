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
    void Remove(int v){
        Node* p=root_;
        Node* fa=nullptr;
        while(p!=nullptr && p->Value()!=v){
            fa=p;
            if(p->Value()>v){
                p=p->Lchild();
            }
            else{
                p=p->Rchild();
            }
        }
        if(p==nullptr) return;
        if(p->Lchild()!=nullptr && p->Rchild()!=nullptr){
            Node* temp=p;
            fa=p;
            p=p->Lchild();
            while(p->Rchild()!=nullptr){
                fa=p;
                p=p->Rchild();
            }
            temp->SetValue(p->Value());
        }
        Node* next=nullptr;
        if(p->Lchild()!=nullptr){
            next=p->Lchild();
        }
        else{
            next=p->Rchild();
        }
        if(fa==nullptr){
            root_=next;
        }
        else if(fa->Lchild()==p){
            fa->SetLchild(next);
        }
        else{
            fa->SetRchild(next);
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
    std::string del;
    std::getline(std::cin,input);
    std::getline(std::cin,del);
    std::vector<int> arr;
    std::vector<int> rm;
    std::stringstream ss(input);
    std::stringstream r(del);
    std::string element;
    while(std::getline(ss,element,' ')){
        arr.push_back(std::stoi(element));
    }
    while(std::getline(r,element,' ')){
        rm.push_back(std::stoi(element));
    }
    BST tree;
    for(int& x:arr){
        tree.Insert(x);
    }
    for(int& x:rm){
        tree.Remove(x);
    }
    tree.InOrder();
    return 0;
}