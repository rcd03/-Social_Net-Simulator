#include <bits/stdc++.h>
#include<ctime>
using namespace std;
#ifndef AVL_POSTS_H
#define AVL_POSTS_H

class AVL_posts{
    struct Node{
    public:
    time_t posttime;
    string content;//private so that cant be changed
    Node*left;Node*right;int height;
    Node(time_t post,string content){
        this->content=content;
        posttime=post;
        height=0;
        left=nullptr;
        right=nullptr;
    }
};
    int total;
    Node* root;

    int height(Node* node){
        if(node==nullptr)return -1;
        return node->height;
    }
    int get_balance(Node*node){
        if(node==nullptr)return 0;
        return (height(node->left)-height(node->right));
    }
    Node* leftrotate(Node* x){
        Node*y=x->right;
        Node*temp=y->left;
        x->right=temp;
        y->left=x;
        x->height=1+max(height(x->left),height(x->right));
        y->height=1+max(height(y->left),height(y->right));
        return y;
    }
    Node* rightrotate(Node* x){
        Node*y=x->left;
        Node*temp=y->right;
        x->left=temp;
        y->right=x;
        x->height=1+max(height(x->left),height(x->right));
        y->height=1+max(height(y->left),height(y->right));
        return y;
    }

    Node* minValueNode(Node* node) {
        while (node->left!=nullptr){
            node=node->left;
        }
        return node;
    }

    Node* insert(Node* node, Node* cur){
        if(cur == nullptr){
            return node;
        }
        
        if(node->posttime >= cur->posttime){
            cur->right = insert(node, cur->right);
        } else {
            cur->left = insert(node, cur->left);
        }
        
        cur->height = 1 + max(height(cur->left), height(cur->right));
        
        int balance = get_balance(cur);
        
        // Left heavy case
        if(balance > 1){
            int leftBalance = get_balance(cur->left);
            if(leftBalance >= 0){
                // Left-Left case
                return rightrotate(cur);
            } else {
                // Left-Right case
                cur->left = leftrotate(cur->left);
                return rightrotate(cur);
            }
        }
        
        // Right heavy case
        if(balance < -1){
            int rightBalance = get_balance(cur->right);
            if(rightBalance <= 0){
                // Right-Right case
                return leftrotate(cur);
            } else {
                // Right-Left case
                cur->right = rightrotate(cur->right);
                return leftrotate(cur);
            }
        }
        
        return cur;
    }

    public:
    AVL_posts(){
        root=nullptr;total=0;
    }   
    void addnewpost(string content,time_t post){
        Node* node=new Node(post,content);
        root=insert(node,root);
        total++;
        cout<<"posted successfully"<<endl;
    }
    int size(){
        return total;
    }
    void outorder(int n){
        if(root==nullptr){
            cout<<"no posts to show "<<endl;return;
        }
        stack<Node*>s;
        Node* cur=root;int count=0;int m=min(n,total);
        cout<<"Showing latest "<<m<<" posts "<<endl;
        while(cur!=nullptr||!s.empty()){
            while(cur!=nullptr){
                s.push(cur);
                cur=cur->right;
            }
            cur=s.top();s.pop();
            cout<<"Posted at : "<<ctime(&(cur->posttime));
            cout<<cur->content<<endl;
            count++;
            if(count==n)break;
            cur=cur->left;
        }
        if(count <n)cout<<"there were less than "<<n<<" posts "<<endl;
    }
};

#endif