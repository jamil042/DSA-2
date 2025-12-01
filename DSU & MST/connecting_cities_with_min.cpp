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

    void unit(int a,int b)
    {
        int A=findR(a);
        int B=findR(b);
        if(A!=B)
        {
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
        }


    }

    int solve(vector<vector<int>> &conct,int n)
    {
        sort(conct.begin(),conct.end(),[](const vector<int>&a,const vector<int>&b) {
        return a[2] < b[2]; });

        int mincost=0,cnt=0;
        for(int i=0;i<conct.size()&&cnt<n-1;i++)
        {
            int u=conct[i][0];
            int v=conct[i][1];
            int w=conct[i][2];

            int A=findR(u);
            int B=findR(v);
            if(A!=B)
            {
                unit(A,B);
                mincost+=w;
                cnt++;
            }
        }
        if(cnt!=n-1)
        {
            return -1;
        }
        return mincost;
    }

};

int main()
{
    int n,m;
    cin>>n>>m;
    dsu dj(n);
    vector<vector<int>> conct(m);
    for(int i=0;i<m;i++)
    {
        int a,b,wt;
        cin>>a>>b>>wt;
        a--,b--;
        conct[i]={a,b,wt};
    }
    cout<<dj.solve(conct,n);
}
/*
3 3
1 2 5
1 3 6
2 3 1

4 2
1 2 3
3 4 4
*/


