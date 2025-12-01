#include<bits/stdc++.h>
using namespace std;

bool knapsack(vector<int>&nums)
{
    int n=nums.size();
    int sum=accumulate(nums.begin(),nums.end(),0);
    if(sum%2!=0)
    {
        return false;
    }
    int tar=sum/2;
    vector<vector<int>>dp(n+1,vector<int>(tar+1,0));
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=tar;j++)
        {
            int val=nums[i-1];
            if(val<=j)
            {
                dp[i][j]=max(dp[i-1][j],val+dp[i-1][j-val]);
            }
            else
                dp[i][j]=dp[i-1][j];
        }
    }
    if(dp[n][tar]==tar)
        return true;

    return false;
}

int main()
{
    vector<int>nums(200);

    for(int i=0;i<4;i++)
    {
        int a;
        cin>>a;
        nums[i]=a;
    }
    if(knapsack(nums))
    {
        cout<<"True"<<endl;
    }
    else
        cout<<"False"<<endl;
}
