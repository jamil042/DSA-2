#include <bits/stdc++.h>
using namespace std;

class Edge
{
    public:
    int u,v,wt;
    Edge(int a,int b,int c)
    {
        u=a;v=b;wt=c;
    }
};

class Graph
{
    public:
    vector<Edge> edges;
    int v;
    vector<int>par;
    vector<int>rank;

    Graph(int a)
    {
        v=a;
        par.resize(a);
        rank.resize(a);
        for(int i=0;i<a;i++)
        {
            par[i]=i;
            rank[i]=0;
        }
    }
    int find(int x)
    {
        if(par[x]==x)
        return x;

        return par[x]=find(par[x]);
    }
    void union_(int a,int b)
    {
        int parA=find(a);
        int parB=find(b);

        if(rank[parA]==rank[parB])
        {
            par[parB]=parA;
            rank[parA]++;
        }
        else if(rank[parA]>rank[parB])
        {
            par[parB]=parA;
        }
        else
        par[parA]=parB;
    }
    void AddEdges(int a,int b,int c)
    {
        edges.push_back(Edge(a,b,c));
    }
    void kruskal()
    {
        sort(edges.begin(),edges.end(),[](Edge &a,Edge &b){return a.wt<b.wt;});
        int mincost=0;
        int cnt=0;

        for(int i=0;i<edges.size()&&cnt<v-1;i++)
        {
            Edge e=edges[i];
            int parU=find(e.u);
            int parV=find(e.v);

            if(parU!=parV)
            {
                union_(parU,parV);
                mincost+=e.wt;
                cnt++;
            }
        }
        cout<<"MIN Cost: "<<mincost<<endl;
    }
};

int main()
{
    
}