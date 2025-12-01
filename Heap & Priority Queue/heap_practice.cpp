#include<bits/stdc++.h>
using namespace std;

class bill
{
public:
    string name;
    int amount;
    int time;

    bill()
    {

    }
    bill(string n,int a,int t)
    {
        name=n;
        amount=a;
        time=t;
    }
};

class priority_Queue
{
    bill heap[100];
    int size_;
    void swap_(bill &a,bill &b)
    {
        bill t=a;
        a=b;
        b=t;
    }
    void heapifyUp(int idx)
    {
        if(idx<1 || idx>size_)
        {
            cout<<"invalid"<<endl;
            return;
        }
        if(heap[idx].amount>heap[idx/2].amount)
        {
            swap_(heap[idx],heap[idx/2]);
        }
        else if(heap[idx].amount==heap[idx/2].amount)
        {
            if(heap[idx].time<heap[idx/2].time)
            {
                swap_(heap[idx],heap[idx/2]);
            }
        }
        heapifyUp(idx/2);
    }

    void heapifyDown(int idx)
    {
        int large=idx;
        int left=2*idx;
        int right=2*idx+1;

        if(left<=size_ && (heap[left].amount>heap[large].amount || (heap[left].amount==heap[large].amount && heap[left].time<heap[large].time)))
        {
            large=left;
        }
        if(right<=size_ &&(heap[right].amount>heap[large].amount || (heap[right].amount==heap[large].amount && heap[right].time<heap[large].time)))
        {
            large=right;
        }
        if(large!=idx)
        {
            swap_(heap[large],heap[idx]);
            heapifyDown(large);
        }
    }

public:
    priority_Queue()
    {
        size_=0;
    }

    void enqueue(string s,int a,int t)
    {
        heap[++size_]=bill(s,a,t);
        heapifyUp(size_);
    }

    bill peek()
    {
        return heap[1];
    }
    bill dequeue()
    {
        bill a=heap[1];
        swap_(heap[1],heap[size_]);
        size_--;
        heapifyDown(1);
        return a;
    }
    void update(string s,int a)
    {
        for(int i=1;i<=size_;i++)
        {
            if(s==heap[i].name)
            {
                heap[i].amount=a;
                heapifyUp(i);
                break;
            }
        }
    }
    int find_min()
    {
        int m=1;
        for(int i=2;i<=size_;i++)
        {
            if(heap[i].amount<heap[m].amount)
            {
                m=i;
            }
        }
        return m;
    }
    void del(int index)
    {
        swap_(heap[index],heap[size_]);
        size_--;
        if(heap[index].amount>heap[index/2].amount)
        {
            heapifyUp(index);
        }
        else
            heapifyDown(index);
    }
    void del_min()
    {
        int m=find_min();
        del(m);
    }
};
