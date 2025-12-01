#include <bits/stdc++.h>
using namespace std;

int KnapsackTab(vector<int>val,vector<int>wt,int w,int n)
{
    vector<vector<int>> dp(n+1,vector<int>(w+1,0));
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=w;j++)
        {
            int itemwt=wt[i-1];
            int itemval=val[i-1];

            if(itemwt<=j)
            {
                dp[i][j]=max(dp[i-1][j],itemval+dp[i-1][j-itemwt]);
            }
            else
            {
                dp[i][j]=dp[i-1][j];
            }
        }
    }
    for(int i=0;i<=n;i++)
    {
        for(int j=0;j<=w;j++)
        {
            cout<<dp[i][j]<<" ";
        }
        cout<<endl;
    }

    // Backtrack to find the selected items
    vector<int> selectedItems;
    int i = n, j = w;
    while (i > 0 && j > 0) {
        if (dp[i][j] != dp[i - 1][j]) {
            selectedItems.push_back(i - 1); 
            j -= wt[i - 1];
        }
        i--;
    }

    // Print the selected items
    cout << "Selected items: ";
    for (int item : selectedItems) {
        cout << item << " ";
    }
    cout << endl;

    return dp[n][w];
}

int main()
{
    vector<int> val={1,2,3};
    vector<int> wt={4,5,1};
    int w=4;
    int n=3;

    cout<<KnapsackTab(val,wt,w,n)<<endl;
}
