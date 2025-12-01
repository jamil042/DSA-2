#include<bits/stdc++.h>
using namespace std;

int main()
{
    int n,m;
    cin>>n>>m;

    vector<pair<int,int>> adj[n];
    for(int i=0;i<m;i++)
    {
        int a,b,w;
        cin>>a>>b>>w;
        a--,b--;
        adj[a].push_back({b,w});
        adj[b].push_back({a,w});
    }
    int src;
    cin>>src;
    src--;
    int mst[n],key[n],par[n];
    for(int i=0;i<n;i++)
    {
        mst[i]=0;
        key[i]=INT_MAX;
        par[i]=-1;
    }

    key[src]=0;

    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    pq.push({0,src});

    while(!pq.empty())
    {
        int node= pq.top().second;
        pq.pop();
        mst[node]=1;
        for(auto it:adj[node])
        {
            int vertex=it.first;
            int wt=it.second;

            if(wt<key[vertex] && mst[vertex]==0)
            {
                key[vertex]=wt;
                par[vertex]=node;
                pq.push({key[vertex],vertex});
            }
        }
    }
    int t=0;
    for(int i=0;i<n;i++)
    {
        t+=key[i];
    }
    cout<<t<<endl;
}
