#include<bits/stdc++.h>
using namespace std;

class disjointset
{
public:
    int n;
    vector<int> par;
    vector<int> rank_;

    disjointset(int n)
    {
        this->n=n;
        par.resize(n);
        rank_.resize(n);
        for(int i=0;i<n;i++)
        {
            par[i]=i;
            rank_[i]=0;
        }
    }

    int find(int x)
    {
        int p=x;
        if(par[x]!=x)
        {
            par[x]=find(par[x]); // path compression
        }
        return par[x];
    }

    void union_(int a,int b)
    {
        int parA=find(a);
        int parB=find(b);

        if(rank_[parA]==rank_[parB])
        {
            par[parB]=parA;
            rank_[parA]++;
        }
        else if(rank_[parA]>rank_[parB])
        {
            par[parB]=parA;
        }
        else
        {
            par[parA]=parB;
        }
    }

    void getInfo()
    {
        for(int i=0;i<n;i++)
        {
            cout<<i<<" : "<<par[i]<<" , "<<rank_[i]<<endl;
        }
    }
};

int main()
{
    int n;
    cin>>n;

    disjointset dj(n);
    dj.union_(0,2);
    dj.union_(1,3);
    dj.union_(2,5);
    dj.union_(0,3);
    dj.union_(0,4);

    dj.getInfo();
}
