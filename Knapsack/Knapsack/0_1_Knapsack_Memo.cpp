#include <bits/stdc++.h>
using namespace std;

int KnapsackMemo(vector<vector<int>>& dp, vector<int> val, vector<int> wt, int w, int n) //O(n*w)
{
    if(w==0 || n==0)
    {
        return 0;
    }

    int itemwt=wt[n-1];
    int itemval=val[n-1];

    if(dp[n][w]!=-1)
    {
        return dp[n][w];
    }
    if(w>=itemwt)
    {
        dp[n][w]=max(KnapsackMemo(dp,val,wt,w,n-1),itemval+KnapsackMemo(dp,val,wt,w-itemwt,n-1));
    }
    else
    {
        dp[n][w]=KnapsackMemo(dp,val,wt,w,n-1);
    }
    return dp[n][w];
}

int main()
{
    vector<int> val={15,14,10,45,30};
    vector<int> wt={2,5,1,3,4};

    int w=7;
    int n=5;

    vector<vector<int>> dp(n+1, vector<int>(w+1, -1));
    for(int i=0;i<=n;i++)
    {
        for(int j=0;j<=w;j++)
        {
            dp[i][j]=-1;
        }
    }
    cout<<KnapsackMemo(dp,val,wt,w,n)<<endl;
}