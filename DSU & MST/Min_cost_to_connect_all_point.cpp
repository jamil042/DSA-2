#include<bits/stdc++.h>
using namespace std;

class dsu
{
public:
    int v;
    vector<int> par;
    vector<int>ra;

    dsu(int n)
    {
        v=n;
        par.resize(v);
        ra.resize(v);
        for(int i=0;i<n;i++)
        {
            par[i]=i;
            ra[i]=0;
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
        int u=findR(a);
        int v=findR(b);

            if(ra[u]==ra[v])
            {
                par[u]=v;
                ra[v]++;
            }
            else if(ra[u]>ra[v])
            {
                par[v]=u;
            }
            else
                par[u]=v;


    }

    int solve(vector<vector<int>> &adj)
    {
        int n=adj.size();
        vector<vector<int>> real;
        for(int i=0;i<n;i++)
        {
            for(int j=i+1;j<n;j++)
            {
                int wt= abs(adj[i][0]-adj[j][0])+abs(adj[i][1]-adj[j][1]);
                real.push_back({i,j,wt});

            }
        }

        sort(real.begin(),real.end(), [](vector<int> &a,vector<int> &b){return a[2]<b[2];});
        int mincost=0,cnt=0;

        for(int i=0;i<real.size()&&cnt<n-1;i++)
        {
            int u=real[i][0];
            int v=real[i][1];
            int w=real[i][2];

            int A=findR(u);
            int B=findR(v);

            if(A!=B)
            {
                unit(A,B);
                mincost+=w;
                cnt++;
            }
        }
        return mincost;
    }
};

int main()
{
    int n;
    cin>>n;
    dsu dj(n);
    vector<vector<int>> adj(n);
    for(int i=0;i<n;i++)
    {
        int a,b;
        cin>>a>>b;

        adj[i]={a,b};
    }
    cout<<dj.solve(adj)<<endl;

}

/*
5
0 0
2 2
3 10
5 2
7 0
*/
