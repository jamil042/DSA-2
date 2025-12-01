#include <bits/stdc++.h>
using namespace std;

class Node
{
    public:
    pair<bool,int> Eow;
    Node *child[26];
    int cnt;
    Node()
    {
        Eow.first=false;
        Eow.second=0;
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
        cur->Eow.first=true;
        cur->Eow.second=s.size();
    }
    void long_word(Node *cur,string s="")
    {
        vector<string> words;
        if(cur->Eow.first)
        {
           words.push_back(s);
           return;
        }
        for(int i=0;i<26;i++)
        {
            if(cur->child[i]==NULL)
            continue;

            char ch= i+'a';
            long_word(cur->child[i],s+ch);

        }

        sort(words.begin(),words.end(),[](const string &a,const string &b){if(a.size()!=b.size())return a.size()>b.size();return a<b;});
        cout<<words[0];
    }
    

};

int main()
{
    //cout<<"Words: ";
    Trie t;
    t.insert("w");
    t.insert("wo");
    t.insert("wor");
    t.insert("world");
    t.long_word(t.root);
}