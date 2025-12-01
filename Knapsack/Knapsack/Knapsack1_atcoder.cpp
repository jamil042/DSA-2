#include<bits/stdc++.h>
using namespace std;
int knapsack(vector<int>&wt,vector<int>&val,int w)
{
    int n=wt.size();
    vector<vector<int>>dp(n+1,vector<int>(w+1,0));
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=w;j++)
        {
            int itemWt=wt[i-1];
            int itemVal=val[i-1];
            if(itemWt<=j)
            {
                dp[i][j]=max(dp[i-1][j],itemVal+dp[i-1][j-itemWt]);
            }
            else
                dp[i][j]=dp[i-1][j];
        }
    }
    return dp[n][w];
}
int main()
{
    int n,W;
    cin>>n>>W;
    vector<int>wt(n+1);
    vector<int>val(n+1);
    for(int i=0;i<n;i++)
    {
        int w,v;
        cin>>w>>v;

        wt[i]=w;
        val[i]=v;
    }

    cout<<knapsack(wt,val,W);
}
