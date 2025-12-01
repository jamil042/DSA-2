#include<bits/stdc++.h>
using namespace std;

class Node
{
public:
    Node *child[26];
    bool Eow;

    Node()
    {
        Eow=false;
        for(int i=0;i<26;i++)
        {
            child[i]=NULL;
        }
    }
};

class Trie
{
public:
    Node *root;
    Trie()
    {
        root=new Node();
    }

    void insert(string s)
    {
        Node *cur=root;
        for(int i=0;i<s.size();i++)
        {
            int j=s[i]-'a';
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
            int j=s[i]-'a';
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
            char c=i+'a';
            printTrie(cur->child[i],s+c);
        }
    }
};

int main()
{
    Trie t;
    t.insert("mist");
    t.insert("bubt");
    t.insert("buet");
    t.insert("mit");
    t.insert("cu");
    t.insert("exam");
    t.insert("exit");

    t.printTrie(t.root);
    cout<<t.search("mist")<<endl;
    cout<<t.search("mi")<<endl; /// return false in cur->EoW
    cout<<t.search("cuet")<<endl; /// return false in condition because no 'c' is not in any edge
}
