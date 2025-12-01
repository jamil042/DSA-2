#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    void merge(vector<int>&arr,int s,int mid,int e)
    {
        int i=s;
        int j=mid+1;

        vector<int>tmp;

        while(i<=mid && j<=e)
        {
            if(arr[i]<=arr[j])
            {
                tmp.push_back(arr[i]);
                i++;
            }
            else
            {
                tmp.push_back(arr[j]);
                j++;
            }
        }
        while(i<=mid)
        {
            tmp.push_back(arr[i]);
            i++;
        }
        while(j<=e)
        {
            tmp.push_back(arr[j]);
            j++;
        }

        for(int k=s,x=0;k<=e;k++)
        {
            arr[k]=tmp[x];
            x++;
        }
    }
    void mergeSort(vector<int>& arr, int l, int r) {
        // code here
        if(l>=r)
        return;

        int mid=(l+r)/2;
        mergeSort(arr,l,mid);
        mergeSort(arr,mid+1,r);

        merge(arr,l,mid,r);
    }
};

int main() {
    vector<int> ar={3,2,52,2,234,0};
    Solution ss;
    ss.mergeSort(ar,0,5);

    for(int i=0;i<6;i++)
    {
        cout<<ar[i]<<" ";
    }
}
