#include <bits/stdc++.h>
using namespace std;


int main()
{
    int n,e;
    cin>>n>>e;

    vector<pair<int,int>> graph[n];

    for(int i=0;i<e;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;

        graph[u].push_back({v,w});
        graph[v].push_back({u,w});
    }
    int key[n],par[n],mst[n];
    for(int i=0;i<n;i++)
    {
        key[i]=INT_MAX;
        par[i]=-1;
        mst[i]=0;
    }
    // {Weight,vertex}
    priority_queue<pair<int,int> , vector<pair<int,int>> , greater<pair<int,int>> > pq;
    key[0]=0;

    pq.push({0,0});

    while(!pq.empty())
    {
        int tmp=pq.top().second;
        pq.pop();

        mst[tmp]=1;
        for(auto it: graph[tmp])
        {
            int vertex=it.first;
            int weight=it.second;

            if(weight<key[vertex] && mst[vertex]==0)
            {
                key[vertex]=weight;
                par[vertex]=tmp;
                pq.push({key[vertex],vertex});
            }
        }
    }

    int cost=0;
    cout<<"Minimum cost of MST : ";
    for(int i=0;i<n;i++)
    cost+=key[i];

    cout<<cost<<endl;

     cout << "Parent array: ";
    for (int i = 0; i < n; i++) {
        cout << par[i] << " ";
    }
    cout << endl;

    cout << "MST Edges:\n";
    for (int i = n-1;i>0;i--) {
        if(par[i]==-1)
        continue;
        cout << par[i] << " --> " << i <<"(weight: "<<key[i]<<")"<<endl;
    }
}

/*
4 5
0 1 10
0 2 15
0 3 30
1 2 40
3 2 60

9 11
0 1 30
1 2 60
2 3 30
3 4 30
4 2 60
2 5 80
5 6 30
0 7 30
8 0 40
0 4 20
7 1 20
*/
