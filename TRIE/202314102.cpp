#include<bits/stdc++.h>
using namespace std;

class Node
{
public:
    bool eow;
    Node *child[26];
    int cnt;

    Node()
    {
        eow=false;
        for(int i=0;i<26;i++)
        {
            child[i]=NULL;
        }
        cnt=0;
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
            int j=s[i]-'A';
            if(cur->child[j]==NULL)
            {
                cur->child[j]=new Node();
            }
            if(cur->eow)
            {
                cur->cnt++;
            }
            cur=cur->child[j];
        }
        cur->eow=true;
    }

    string best_DNA()
    {
        Node *cur=root;
        string a="";
        string s="";
        int max_=0;
        for(int i=0;i<26;i++)
        {
            if(cur->child[i]==NULL)
             continue;

            s="";
            Node *node=cur->child[i];
            s+=(i+'A');

            while(node!=NULL)
            {
                if(node->cnt>max_)
                {
                    max_=node->cnt;
                    a=s;
                }
                bool c = false;
                for(int j=0;j<26;j++)
                {
                    if(node->child[j]!=NULL)
                    {
                        node=node->child[j];
                        s+=(j+'A');
                        c = true;
                        break;
                    }
                }
                if(!c)
                break;
            }
        }
        return a;
    }
};

int main()
{
    int t;
    cin>>t;
    Trie trie;
    while(t--)
    {
        int a;
        cin>>a;
        if(a==1)
        {
            string s;
            cin>>s;
            trie.insert(s);
        }
        else
        {
            cout<<trie.best_DNA()<<endl;
        }
    }
}
