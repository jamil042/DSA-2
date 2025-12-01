#include<bits/stdc++.h>
using namespace std;

class Node
{
    public:
    bool Eow;
    Node *child[26];

    Node()
    {
        for(int i=0;i<26;i++)
        {
            child[i]=NULL;
        }
        Eow=false;
    }
};

class Trie
{
    Node *root;
    public:
    Trie()
    {
        root=new Node();
    }
    Node *get_root()
    {
        return root;
    }
    void insert(string s)
    {
        Node *cur=root;
        for(int i=0;i<s.size();i++)
        {
            int j=s[i]-'A';
            if(cur->child[j]==NULL)
            {
                cur->child[j]=new Node();
            }
            cur=cur->child[j];
        }
        cur->Eow=true;
    }

    bool search(string s)
    {
        Node *cur=root;
        for(int i=0;i<s.size();i++)
        {
            int j=s[i]-'A';
            if(cur->child[j]==NULL)
            return false;

            cur=cur->child[j];
        }
        return cur->Eow;
    }

    void printTrie(Node *cur,string s="")
    {
        if(cur->Eow)
        {
            cout<<s<<endl;
            return;
        }
        for(int i=0;i<26;i++)
        {
            if(cur->child[i]==NULL)
            continue;
            char ch=i+'A';
            printTrie(cur->child[i],s+ch);
        }
    }

};


int main()
{
    Trie t;
    t.insert("MIST");
    t.insert("MIT");
    t.insert("BUET");
    t.insert("BUBT");
    t.insert("MISTDS");
    t.insert("JAMIL");
    t.insert("IIT");

    t.printTrie(t.get_root());

    if(t.search("MISTDS"))
    {
        cout<<"MISTDS is found in TRIE"<<endl;
    }
    if(t.search("MIT"))
    cout<<"MIT is found in TRIE"<<endl;

    if(t.search("MITT"))
    {
        cout<<"True"<<endl;
    }
    else 
    cout<<"Not found"<<endl;
}