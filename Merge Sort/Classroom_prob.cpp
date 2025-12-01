#include <bits/stdc++.h>
using namespace std;

int cnt = 0;
void merge(vector<int>&v,int lo,int mid,int hig)
{
     int l = lo;
     int r = mid+1;
     vector<int>tmp;
     while(l<=mid && r<=hig)
     {
          if(v[l]<=v[r])
          {
              tmp.push_back(v[l]);
              l++;
          }
          else
          {
              tmp.push_back(v[r]);
              r++;
              cnt+=(mid-l+1);
          }
     }
     while(l<=mid)
     {
         tmp.push_back(v[l]);
         l++;
     }
     while(r<=hig)
     {
         tmp.push_back(v[r]);
         r++;
     }
     for(int i=lo,x=0;i<=hig;i++)
     {
           v[i] = tmp[x];
           x++;
     }
}
void merge_sort(vector<int>&v,int lo,int hig)
{
     if(lo>=hig) return;
     int mid = (lo+hig)/2;
     merge_sort(v,lo,mid);
     merge_sort(v,mid+1,hig);
     merge(v,lo,mid,hig);
}
int main()
 {
    int n;
    cin>>n;
    vector<int>v(n);
    for(int i=0;i<n;i++)
    cin>>v[i];
    merge_sort(v,0,n-1);
    for(int i=0;i<n;i++)
    cout<<v[i]<<" ";
    cout<<endl<<cnt;
}

