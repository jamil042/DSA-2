#include<bits/stdc++.h>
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
    vector<int> par;
    vector<int> rank_;

    Graph(int a)
    {
        v=a;
        par.resize(v);
        rank_.resize(v);
        for(int i=0;i<v;i++)
        {
            par[i]=i;
            rank_[i]=0;
        }
    }
    int find(int x)
    {
        if(par[x]!=x)
        {
            par[x]=find(par[x]);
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

    void addEdge(int a,int b,int c)
    {
        edges.push_back(Edge(a,b,c));
    }

    void kruskals() /// 0(E logE) : Overall
    {
        ///lamda function for sort - 0(E logE)
        sort(edges.begin(),edges.end(),[](Edge &a,Edge &b){return a.wt<b.wt;});
        int mincoast=0;
        int cnt=0;
        for(int i=0;i<edges.size() && cnt<v-1;i++) /// 0(E)
        {
            Edge e=edges[i];
            int parU=find(e.u);
            int parV=find(e.v);
            if(parU!=parV)
            {
                union_(parU,parV);
                mincoast+=e.wt;
                cnt++;
            }
        }
        cout<<"min cost : "<<mincoast<<endl;
    }
};



int main()
{
    Graph graph(4);
    graph.addEdge(0,1,10);
    graph.addEdge(0,2,15);
    graph.addEdge(0,3,30);
    graph.addEdge(1,3,40);
    graph.addEdge(2,3,50);

    graph.kruskals();
}
