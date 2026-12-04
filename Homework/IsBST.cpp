#include<iostream>
#include<stack>
#include<string>
#include<vector>

class Node{
public:
    int data;
    Node* left;
    Node* right;
    Node(int d,Node* l=nullptr,Node* r=nullptr):data(d),left(l),right(r){}
};

Node* build(const std::string& s,int& i){
    if(i>s.size()-1) return nullptr;
    char c=s[i++];
    if(c=='*') return nullptr;
    Node* root=new Node(c-'0');
    root->left=build(s,i);
    root->right=build(s,i);
    return root;
}

void inorder(std::vector<int>& a,Node* n){
    if(n==nullptr) return;
    inorder(a,n->left);
    a.push_back(n->data);
    inorder(a,n->right);
}

int main(){
    std::string preorder;
    while(std::cin >> preorder){
        int pos=0;
        Node* root=build(preorder,pos);
        std::vector<int> arr;
        inorder(arr,root);
        bool flag=true;
        for(int i=0;i<arr.size()-1;i++){
            if(arr[i]>arr[i+1]){
                flag=false;
                break;
            }
        }
        std::cout << (flag?"YES":"NO") << std::endl;
    }
    return 0;
}