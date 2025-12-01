#include<bits/stdc++.h>
using namespace std;

bool bfs(vector<vector<int>>&graph,int s,int t,vector<int>&par)
{
    int n=graph.size();
    vector<bool>vis(n,false);

    queue<int>q;
    q.push(s);
    vis[s]=true;
    par[s]=-1;

    while(!q.empty())
    {
        int u=q.front();
        q.pop();

        for(int v=0;v<n;v++)
        {
            if(vis[v]==false && graph[u][v]>0)
            {
                if(v==t)
                {
                    par[v]=u;
                    return true;
                }
                q.push(v);
                par[v]=u;
                vis[v]=true;
            }
        }
    }
    return false;
}

int max_flow(vector<vector<int>>graph,int s,int t)
{
    int max_flow=0;
    int n=graph.size();
    vector<int>par(n,-1);

    while(bfs(graph,s,t,par))
    {
        int path_flow=INT_MAX;
        for(int v=t;v!=s;v=par[v])
        {
            int u=par[v];
            path_flow=min(path_flow,graph[u][v]);
        }

        for(int v=t;v!=s;v=par[v])
        {
            int u=par[v];
            graph[u][v]-=path_flow;
            graph[v][u]+=path_flow;
        }
        max_flow+=path_flow;
    }
    return max_flow;
}

int main()
{
    vector<vector<int>> graph={ { 0, 16, 13, 0, 0, 0 },
                                { 0, 0, 10, 12, 0, 0 },
                                { 0, 4, 0, 0, 14, 0 },
                                { 0, 0, 9, 0, 0, 20 },
                                { 0, 0, 0, 7, 0, 4 },
                                { 0, 0, 0, 0, 0, 0 }
                              };
    int ans=max_flow(graph,0,5);
    cout<<ans;
}
