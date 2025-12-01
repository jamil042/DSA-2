#include <bits/stdc++.h>
using namespace std;

class dsu
{
public:
    vector<int>par;
    vector<int>rank_;
    int v;
    dsu(int n)
    {
        v=n;
        par.resize(v);
        rank_.resize(v);
        for(int i=0;i<v;i++)
        {
            par[i]=i;
            rank_[i]=0;
        }
    }

    int findR(int x)
    {
        if(par[x]!=x)
        {
            par[x]=findR(par[x]);
        }
        return par[x];
    }

    bool unit(int a,int b)
    {
        int A=findR(a);
        int B=findR(b);

        if(A==B)
            return false;
        if(rank_[A]==rank_[B])
        {
            par[B]=A;
            rank_[A]++;

        }
        else if(rank_[A]>rank_[B])
        {
            par[B]=A;

        }
        else
        {
            par[A]=B;

        }
        return true;

    }
    int earliest(vector<vector<int>> &logs,int n)
    {
        int cnt=0;

        for(auto it: logs)
        {
            int a=it[1];
            int b=it[2];
            int t=it[0];
            if(unit(a,b))
            cnt=t;
        }
        return cnt;
    }
};

int main()
{
    int n,m;
    cin>>n>>m;
    dsu dj(n);
    vector<vector<int>> logs(m);
    for(int i=0;i<m;i++)
    {
        int t,a,b;
        cin>>t>>a>>b;

        logs[i]={t,a,b};
    }
    cout<<dj.earliest(logs,n)<<endl;
}


/*
6 8
20190101 0 1
20190104 3 4
20190107 2 3
20190211 1 5
20190224 2 4
20190301 0 3
20190312 1 2
20190322 4 5
*/
