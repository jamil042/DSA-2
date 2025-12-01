#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    int partition(vector<int>& arr, int low, int high) {
        // code here
        int pivot=arr[high];
        int i=low-1;

        for(int j=low;j<high;j++)
        {
            if(arr[j]<=pivot)
            {
                i++;
                swap(arr[i],arr[j]);
            }
        }
        i++;
        swap(arr[i],arr[high]);

        return i;
    }

    void quickSort(vector<int>& arr, int low, int high) {
        // code here
        if(low>=high)
        return;

        int pivotidx=partition(arr,low,high);

        quickSort(arr,low,pivotidx-1);
        quickSort(arr,pivotidx+1,high);
    }
};


int main() {
    vector<int> ar={3,2,52,1,234,0};
    Solution ss;
    ss.quickSort(ar,0,5);

    for(int i=0;i<6;i++)
    {
        cout<<ar[i]<<" ";
    }

}

// } Driver Code Ends
