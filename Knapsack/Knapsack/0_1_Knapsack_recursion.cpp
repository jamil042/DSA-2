#include <bits/stdc++.h>
using namespace std;

int KnapsackRecursion(vector<int> val,vector<int> wt,int w,int n) //O(2^n)
{
    int itemwt=wt[n-1];
    int itemval=val[n-1];

    if(n==0 || w==0)
    {
        return 0;
    }
    
    if(w>=itemwt)
    {
        return max(KnapsackRecursion(val,wt,w,n-1),itemval+KnapsackRecursion(val,wt,w-itemwt,n-1));
    }
    else
    {
        return KnapsackRecursion(val,wt,w,n-1);
    }
}

int main()
{
    vector<int> val = {15,14,10,45,30};
    vector<int> wt = { 2, 5, 1, 3, 4};
    int W = 7;
    int n=5;

    cout<<KnapsackRecursion(val,wt,W,n);
}