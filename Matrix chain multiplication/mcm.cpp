#include<bits/stdc++.h>
using namespace std;

vector<vector<int>>dp(100,vector<int>(100,0));
vector<vector<int>>s(100,vector<int>(100,-1));

int mcmRec(vector<int>ar,int i,int j)
{
    if(i==j)
        return 0;

    int ans=INT_MAX;
    for(int k=i;k<j;k++)
    {
        int c1=mcmRec(ar,i,k);
        int c2=mcmRec(ar,k+1,j);

        int total_cost=c1+c2+(ar[i-1]*ar[k]*ar[j]);

        ans=min(ans,total_cost);
    }
    return ans;
}

int mcmMemo(vector<int>ar,int i,int j)
{
    if(i==j)
    {
        return 0;
    }
    if(dp[i][j]!=-1)
    {
        return dp[i][j];
    }
    int ans=INT_MAX;
    for(int k=i;k<j;k++)
    {
        int c1=mcmMemo(ar,i,k);
        int c2=mcmMemo(ar,k+1,j);

        int t_c=c1+c2+(ar[i-1]*ar[k]*ar[j]);

        ans=min(ans,t_c);
    }
    return dp[i][j]=ans;
}

int mcmTab(vector<int>ar,int i,int j)
{
    int n=ar.size();
    for(int len=2;len<n;len++)
    {
        for(int i=1;i<n-len+1;i++)
        {
            int j=i+len-1;
            dp[i][j]=INT_MAX;
            for(int k=i;k<j;k++)
            {
                int c1=dp[i][k];
                int c2=dp[k+1][j];

                int t_c=c1+c2+(ar[i-1]*ar[k]*ar[j]);

                if(t_c<dp[i][j])
                {
                    dp[i][j]=t_c;
                    s[i][j]=k;
                }
            }
        }
    }
    return dp[1][n-1];
}

void printSequence(int i,int j)
{
    if(i==j)
    {
        cout<<"A"<<i;
        return;
    }

    cout<<"(";
    printSequence(i,s[i][j]);
    printSequence(s[i][j]+1,j);
    cout<<")";
}

int main()
{
    vector<int>ar={20,35,15,5,10,30};
    int n=ar.size();

    /*
    int total=mcmRec(ar,1,n-1);
    cout<<total<<endl;
    */

    /*
    int total=mcmMemo(ar,1,n-1);
    cout<<total<<endl;
    for(int i=1;i<n;i++)
    {
        for(int j=1;j<n;j++)
        {
            cout<<dp[i][j]<<" ";
        }
        cout<<endl;
    }
    */

    int t=mcmTab(ar,1,n-1);
    cout<<t<<endl;

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cout<<dp[i][j]<<" ";
        }
        cout<<endl;
    }
    printSequence(1,n-1);
}
