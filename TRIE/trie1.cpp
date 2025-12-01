#include<bits/stdc++.h>
using namespace std;

struct Node
{
    bool EoW;
    Node *child[26];
};

Node *createNode() /// we can also assign this in constructor
{
    Node *n=(Node*)malloc(sizeof(Node)); ///reserve from heap memory and it return a void so we typecast in node
    n->EoW=false;
    for(int i=0;i<26;i++)
    {
        n->child[i]=NULL;
    }
    return n;
}
Node *root;
void insert(string s)
{
    Node *cur= root;
    for(int i=0;i<s.size();i++)
    {
        int j=s[i]-'a';
        if(cur->child[j]==NULL)
        {
            cur->child[j]=createNode();
        }
        cur=cur->child[j];
    }
    cur->EoW=true;
}

bool search(string s)
{
    Node *cur= root;

    for(int i=0;i<s.size();i++)
    {
        int j=s[i]-'a';
        if(cur->child[j]==NULL)
        {
            return false;
        }
        cur=cur->child[j];
    }
    return cur->EoW;
}

bool isLeaf(Node* cur)
{
    bool ret = true;
    for(int i=0;i<26;i++)
    {
        if(cur->child[i]!=NULL)
            ret = false;
    }
    return ret;
}

bool isJunction(Node* cur) /// true means stop deleting
{
    if(cur->EoW) return true;
    if(isLeaf(cur)) return false;
    return true;
}

void removeEdge(Node *u, char c, int d){
    if(d==0) return;
    int j = c - 'a';
    Node *v = u->child[j];
    u->child[j] = NULL;
    free(v);
}

int deleteNode(string s,Node* cur=root,int i=0)
{
    if(cur==NULL) return 0;
    if(i==s.size())
    {
        if(!cur->EoW) return 0;
        if(isLeaf(cur)==false){
            cur->EoW = 0;
            return 0;
        }
        return 1;
    }
    int j=s[i]-'a';
    int d = deleteNode(s,cur->child[j],i+1);
    removeEdge(cur,s[i],d);
    if(isJunction(cur)) d=0;
    return d;
}


void printTRIE(Node *cur=root,string s="")///default argue
{
    if(cur->EoW)
    {
        cout<<s<<endl;
        return;
    }
    for(int i=0;i<26;i++)
    {
        if(cur->child[i]==NULL)
            continue;
        char ch=i+'a';
        printTRIE(cur->child[i],s+ch);
    }
}

int main()
{
    root=createNode();
    insert("mist");
    insert("bubt");
    insert("buet");
    insert("mit");
    insert("cu");
    insert("exam");
    insert("exit");

    printTRIE();
    cout<<search("mist")<<endl;
    cout<<search("mi")<<endl; /// return false in cur->EoW
    cout<<search("cuet")<<endl; /// return false in condition because no 'c' is not in any edge

    deleteNode("mist");
    cout<<search("mist")<<endl;
}
