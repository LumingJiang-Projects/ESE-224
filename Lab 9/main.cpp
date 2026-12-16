#include<iostream>
#include<queue>
using namespace std;

class Node{
public:
    int d;
    Node *l,*r;
    Node(int v){ d=v; l=r=NULL; }
};

class BinaryTree{
    Node* root;

    void in(Node* n){ if(!n) return; in(n->l); cout<<n->d<<" "; in(n->r); }
    void pre(Node* n){ if(!n) return; cout<<n->d<<" "; pre(n->l); pre(n->r); }
    void post(Node* n){ if(!n) return; post(n->l); post(n->r); cout<<n->d<<" "; }

    int cnt(Node* n){ return n?1+cnt(n->l)+cnt(n->r):0; }

    int leaf(Node* n){
        if(!n) return 0;
        if(!n->l && !n->r) return 1;
        return leaf(n->l)+leaf(n->r);
    }

    int h(Node* n){
        if(!n) return 0;
        return max(h(n->l),h(n->r))+1;
    }

    bool srch(Node* n,int k){
        if(!n) return 0;
        if(n->d==k) return 1;
        return srch(n->l,k)||srch(n->r,k);
    }

    void del(Node* n){
        if(!n) return;
        del(n->l); del(n->r); delete n;
    }

public:
    BinaryTree(){ root=NULL; }
    ~BinaryTree(){ del(root); }

    void insert(int v){
        Node* nn=new Node(v);
        if(!root){ root=nn; return; }

        queue<Node*> q;
        q.push(root);

        while(!q.empty()){
            Node* c=q.front(); q.pop();

            if(!c->l){ c->l=nn; return; }
            else q.push(c->l);

            if(!c->r){ c->r=nn; return; }
            else q.push(c->r);
        }
    }

    void inorder(){ in(root); cout<<endl; }
    void preorder(){ pre(root); cout<<endl; }
    void postorder(){ post(root); cout<<endl; }

    void levelorder(){
        if(!root) return;

        queue<Node*> q;
        q.push(root);

        while(!q.empty()){
            Node* c=q.front(); q.pop();
            cout<<c->d<<" ";

            if(c->l) q.push(c->l);
            if(c->r) q.push(c->r);
        }
        cout<<endl;
    }

    bool search(int k){ return srch(root,k); }
    int nodes(){ return cnt(root); }
    int leaves(){ return leaf(root); }
    int height(){ return h(root); }
};

int main(){
    BinaryTree t;

    for(int i=1;i<=7;i++) t.insert(i);

    cout<<"Inorder: "; t.inorder();
    cout<<"Preorder: "; t.preorder();
    cout<<"Postorder: "; t.postorder();
    cout<<"Levelorder: "; t.levelorder();

    cout<<"Nodes: "<<t.nodes()<<endl;
    cout<<"Leaves: "<<t.leaves()<<endl;
    cout<<"Height: "<<t.height()<<endl;

    cout<<(t.search(5)?"Found":"Not Found")<<endl;

    return 0;
}