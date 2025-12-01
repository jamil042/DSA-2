#include<bits/stdc++.h>
using namespace std;
int n,e,t;
void bellman(vector<pair<pair<int,int>,int>>&g,int *dis,int *par,int st=1)
{
    bool vis[n+1];
    for(int i=1;i<=n;i++)
    {
        dis[i]=INT_MAX;
        vis[i]=false;
    }
    dis[st]=0;
    par[st]=-1;

    for(int i=0;i<n-1;i++)
    {
        for(auto x: g)
        {
           int u=x.first.first,v=x.first.second,w=x.second;
           if(dis[v]>dis[u]+w)
           {
               dis[v]=dis[u]+w;
           }
        }
    }

    for(auto x: g)
    {
        int u=x.first.first,v=x.first.second,w=x.second;
        if(dis[v]>dis[u]+w)
            cout<<"NO Solution"<<endl;
        return;
    }
}
int main()
{
   cin>>n>>e;
   vector<pair<pair<int,int>,int>> edges;
   int d[n+1],p[n+1];
   while(e--)
   {
       int a,b,w;
       cin>>a>>b>>w;
       edges.push_back({{a,b},w});
   }

    bellman(edges,d,p);
    for(int i=1;i<=n;i++)
    {
        cout<<"node "<<i<<" is "<<d[i]<<" distance from 1"<<endl;
    }
//    for(int i=1;i<=n;i++)
//    {
//        cout<<"Parent: "<<p[i]<<endl;
//    }
//    int s=1;
//    int cur=2;
//    while(cur!=-1)
//    {
//        cout<<cur<<" ";
//        cur=p[cur];
//    }
}
/*
5 5
1 2 12
2 4 -2
2 3 -7
4 3 -6
3 5 15
*/
