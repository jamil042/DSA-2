#include<bits/stdc++.h>
using namespace std;
int n,e;
void dijkstra(vector<pair<int,int>>*g,int *dis,int *par,int st=1)
{
    bool vis[n+1];
    for(int i=1;i<=n;i++)
    {
        dis[i]=INT_MAX;
        vis[i]=false;
    }
    dis[st]=0;
    par[st]=-1;

    priority_queue<pair<int,int>> pq;
    pq.push({-dis[st],st});

    while(!pq.empty())
    {
        pair<int,int> pr= pq.top();
        int u=pr.second;
        vis[u]=true;
        pq.pop();
        for(auto x: g[u])
        {
            int v=x.first,w=x.second;
            ///relaxation
            if(vis[v])
                continue;
            if(dis[v]>dis[u]+w)
            {
                dis[v]=dis[u]+w;
                par[v]=u;
                pq.push({-dis[v],v});
            }
        }
    }
}
int main()
{
   cin>>n>>e;
   vector<pair<int,int>> g[n+1];
   int d[n+1],p[n+1];
   while(e--)
   {
       int a,b,w;
       cin>>a>>b>>w;
       g[a].push_back({b,w});
   }

    dijkstra(g,d,p);
    for(int i=1;i<=n;i++)
    {
        cout<<"node "<<i<<" is "<<d[i]<<" distance from 1"<<endl;
    }
    for(int i=1;i<=n;i++)
    {
        cout<<"Parent: "<<p[i]<<endl;
    }
    int s=1;
    int cur=2;
    while(cur!=-1)
    {
        cout<<cur<<" ";
        cur=p[cur];
    }
}
/*
6 10
1 2 50
1 4 10
2 4 15
1 3 45
2 3 10
4 5 15
6 5 3
5 3 35
3 5 30
5 2 20
*/
