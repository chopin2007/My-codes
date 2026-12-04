#include<iostream>
#include<stack>
#include<vector>
#include<sstream>
#include<string>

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
    void SetLeft(Node* n){left=n;}
    void SetRight(Node* n){right=n;}
};

class BST{
private:
    Node* root;
public:
    BST(Node* r=nullptr):root(r){}
    void Insert(int d){
        Node* newNode=new Node(d);
        Node* p=root;
        Node* q=nullptr;
        while(p!=nullptr){
            q=p;
            if(d>p->Data()) p=p->Right();
            else p=p->Left();
        }
        if(q==nullptr) root=newNode;
        else{
            if(d>q->Data()) q->SetRight(newNode);
            else q->SetLeft(newNode);
        }
    }
    int K(int n){
        int t=0;
        std::stack<Node*> s;
        Node* p=root;
        while(p!=nullptr || !s.empty()){
            while(p!=nullptr){
                s.push(p);
                p=p->Left();
            }
            p=s.top();
            s.pop();
            t++;
            if(t==n) return p->Data();
            p=p->Right();
        }
        return -1;
    }
};

int main(){
    std::string input;
    std::getline(std::cin,input);
    std::stringstream ss(input);
    int x;
    std::vector<int> arr;
    while(ss >> x){
        arr.push_back(x);
    }
    BST tree;
    for(int& x:arr){
        tree.Insert(x);
    }
    int k;
    std::cin >> k;
    std::cout << tree.K(k) << std::endl;
    return 0;
}