#include<iostream>

class Node{
public:
    int data;
    int height;
    Node* left;
    Node* right;
};

class AVL{
private:
    Node* root;
    int GetHeight(Node* n){
        if(n==nullptr) return 0;
        else return n->height;
    }
    void UpdateHeight(Node* n){
        if(n!=nullptr){
            int lh=GetHeight(n->left);
            int rh=GetHeight(n->right);
            n->height=std::max(lh,rh)+1;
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
    AVL(Node* r):root(r){}
    
};

int main(){

    return 0;
}