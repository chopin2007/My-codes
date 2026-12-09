#include<iostream>
#include<vector>
#include<queue>
#include<string>
#include<sstream>
#include<algorithm>

class Node{
public:
    int data;
    int height;
    Node* left;
    Node* right;
    Node(int d):data(d){
        height=1;
        left=nullptr;
        right=nullptr;
    }
};

class AVL{
private:
    Node* root;
    int GetHeight(Node* r){
        if(r==nullptr) return 0;
        else return r->height;
    }
    void UpdateHeight(Node* r){
        if(r!=nullptr){
            int lh=GetHeight(r->left);
            int rh=GetHeight(r->right);
            r->height=std::max(lh,rh)+1;
        }
    }
    Node* LeftRotate(Node* n){
        Node* newroot=n->right;
        n->right=newroot->left;
        UpdateHeight(n);
        newroot->left=n;
        UpdateHeight(newroot);
        return newroot;
    }
    Node* RightRotate(Node* n){
        Node* newroot=n->left;
        n->left=newroot->right;
        UpdateHeight(n);
        newroot->right=n;
        UpdateHeight(newroot);
        return newroot;
    }
public:
    AVL(Node* r=nullptr):root(r){}
    void Insert(int v){
        Node* p=root;
        std::vector<Node*> paths;
        while(p!=nullptr){
            paths.push_back(p);
            if(v>p->data){
                p=p->right;
            }
            else{
                p=p->left;
            }
        }
        Node* newNode=new Node(v);
        if(paths.empty()){
            root=newNode;
            return;
        }
        else{
            if(v>paths.back()->data){
                paths.back()->right=newNode;
            }
            else{
                paths.back()->left=newNode;
            }
        }
        for(int i=paths.size()-1;i>=0;i--){
            Node* cur=paths[i];
            int preh=cur->height;
            UpdateHeight(cur);
            if(cur->height==preh){
                break;
            }
            if(GetHeight(cur->left)-GetHeight(cur->right)==2){
                if(GetHeight(cur->left->left)<GetHeight(cur->left->right)){
                    cur->left=LeftRotate(cur->left);
                }
                cur=RightRotate(cur);
            }
            else if(GetHeight(cur->right)-GetHeight(cur->left)==2){
                if(GetHeight(cur->right->right)<GetHeight(cur->right->left)){
                    cur->right=RightRotate(cur->right);
                }
                cur=LeftRotate(cur);
            }
            if(i==0){
                root=cur;
            }
            else{
                if(paths[i-1]->left==paths[i]){
                    paths[i-1]->left=cur;
                }
                else{
                    paths[i-1]->right=cur;
                }
            }
        }
    }
    void Remove(int v){
        Node* p=root;
        std::vector<Node*> paths;
        while(p!=nullptr && v!=p->data){
            paths.push_back(p);
            if(v>p->data){
                p=p->right;
            }
            else{
                p=p->left;
            }
        }
        if(p==nullptr) return;
        Node* delNode=p;
        Node* delParent=paths.empty()?nullptr:paths.back();
        if(p->left!=nullptr && p->right!=nullptr){
            paths.push_back(p);
            Node* temp=p->right;
            Node* tempa=p;
            while(temp->left!=nullptr){
                tempa=temp;
                temp=temp->left;
                paths.push_back(tempa);
            }
            p->data=temp->data;
            delNode=temp;
            delParent=tempa;
        }
        Node* next=nullptr;
        if(delNode->left!=nullptr){
            next=delNode->left;
        }
        else{
            next=delNode->right;
        }
        if(delParent==nullptr){
            root=next;
        }
        else if(delParent->left==delNode){
            delParent->left=next;
        }
        else{
            delParent->right=next;
        }
        delete delNode;
        for(int i=paths.size()-1;i>=0;i--){
            Node* cur=paths[i];
            int preh=cur->height;
            UpdateHeight(cur);
            if(GetHeight(cur->left)-GetHeight(cur->right)==2){
                if(GetHeight(cur->left->left)<GetHeight(cur->left->right)){
                    cur->left=LeftRotate(cur->left);
                }
                cur=RightRotate(cur);
            }
            if(GetHeight(cur->left)-GetHeight(cur->right)==-2){
                if(GetHeight(cur->right->right)<GetHeight(cur->right->left)){
                    cur->right=RightRotate(cur->right);
                }
                cur=LeftRotate(cur);
            }
            if(i==0){
                root=cur;
            }
            else{
                if(paths[i-1]->left==paths[i]){
                    paths[i-1]->left=cur;
                }
                else{
                    paths[i-1]->right=cur;
                }
            }
            if(cur->height==preh){
                break;
            }
        }
    }
    void Levelorder()const{
        if(root==nullptr) return;
        std::queue<Node*> q;
        q.push(root);
        while(!q.empty()){
            Node* p=q.front();
            q.pop();
            if(p!=nullptr){
                std::cout << p->data << " ";
                q.push(p->left);
                q.push(p->right);
            }
        }
        std::cout << "\n";
    }
};

int main(){
    std::string input;
    std::getline(std::cin,input);
    std::vector<int> arr;
    std::stringstream ss(input);
    std::string element;
    while(ss >> element){
        arr.push_back(std::stoi(element));
    }
    AVL tree;
    for(int& x:arr){
        tree.Insert(x);
    }
    int delnum;
    std::cin >> delnum;
    tree.Remove(delnum);
    tree.Levelorder();
    return 0;
}