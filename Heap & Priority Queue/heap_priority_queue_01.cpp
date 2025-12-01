#include<bits/stdc++.h>
using namespace std;
class bill
{
public:
    string name;
    int amount;
    int timestamp;
    bill()
    {
        name=" ";
        amount=0;
        timestamp=0;
    }
    bill(string n,int a,int t)
    {
        name=n;
        amount=a;
        timestamp=t;
    }
};
class Priority_Queue
{
private:
    bill heap[100];
    int size_;
    void swap(bill &a,bill &b)
    {
        bill temp=a;
        a=b;
        b=temp;
    }

    void heapifyUp(int index)
    {
        if(index==1)
        {
            return;
        }
        if(heap[index].amount>heap[index/2].amount)
        {
            swap(heap[index],heap[index/2]);
        }
        if(heap[index].amount==heap[index/2].amount)
        {
            if(heap[index].timestamp<heap[index/2].timestamp)
            {
                swap(heap[index],heap[index/2]);
            }
        }
        heapifyUp(index/2);
    }

    void heapifyDown(int index)
    {
        int large=index;
        int left=2*index;
        int right=2*index+1;
        if(left<=size_ && (heap[left].amount>heap[large].amount||
            (heap[left].amount==heap[large].amount && heap[left].timestamp<heap[large].timestamp)))
                large=left;
        if(right<=size_ && (heap[right].amount>heap[large].amount||
         (heap[right].amount==heap[large].amount && heap[right].timestamp<heap[large].timestamp)))
         large=right;

         if(large!=index)
         {
             swap(heap[index],heap[large]);
             heapifyDown(large);
         }
    }
public:
    Priority_Queue()
    {
        size_=0;
    }

    void Enqueue(string n,int a,int t)
    {
        heap[++size_]=bill(n,a,t);
        heapifyUp(size_);
    }

    void starvation(string n,int a,int t)
    {
        heap[++size_]=bill(n,a,t);
    }
    void peek()
    {
        if(size_==0)
        {
            cout<<"Heap is empty"<<endl;
            return;
        }
        cout<<"Print the highest priority bill:"<<endl;
        cout<<"-------------------------------"<<endl;
        cout<<"Name  :  "<<heap[1].name<<endl;
        cout<<"Amount:  "<<heap[1].amount<<endl;
        cout<<"Serial:  "<<heap[1].timestamp<<endl;
    }

    bill Dequeue()
    {
        if(size_==0)
        {
            bill m;
            cout<<"Heap is empty"<<endl;
            return m;
        }
        else
        {
            bill a=heap[1];
            swap(heap[1],heap[size_]);
            size_--;
            heapifyDown(1);
            return a;
        }

    }

    void Update(string n,int a)
    {
        bool flag=false;
        for(int i=1;i<=size_;i++)
        {
            if(n==heap[i].name)
            {
                heap[i].amount=a;
                heapifyUp(i);
                //heapifyDown(i);
                flag=true;
                break;
            }
        }
        if(!flag)
            cout<<"Customer not found"<<endl;
    }

    int Find_min()
    {
        if(size_==0)
        {
            cout<<"Heap is empty"<<endl;
            return 0;
        }

        int min_=1;
        for(int i=2;i<=size_;i++)
        {
            if(heap[i].amount<heap[min_].amount || (heap[i].amount==heap[min_].amount && heap[i].timestamp<heap[min_].timestamp))
            {
                min_=i;
            }
        }
        return min_;
    }

    void Delete(int index)
    {
        if(index<1 || index>size_)
        {
            cout<<"Invalid index"<<endl;
            return;
        }
        swap(heap[index],heap[size_]);
        size_--;
        if(heap[index].amount>heap[index/2].amount)
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(index);
        }
    }

    void Delete_min()
    {
        int min_idx=Find_min();
        cout<<"Remove the min customer"<<endl;
        cout<<"------------------------"<<endl;
        cout<<"Name  :  "<<heap[min_idx].name<<endl;
        cout<<"Amount:  "<<heap[min_idx].amount<<endl;
        cout<<"Serial:  "<<heap[min_idx].timestamp<<endl;
        Delete(min_idx);

    }

    void print_heap()
    {
        if(size_==0)
        {
            cout<<"No bills in the queue"<<endl;
            return;
        }
        cout<<"Name     Amount      Serial"<<endl;
        cout<<"----     ------      ------"<<endl;

        for(int i=1;i<=size_;i++)
        {
            cout<<heap[i].name<<"       "<<heap[i].amount<<"        "<<heap[i].timestamp<<endl;
        }
    }
};
int main()
{
    //bill Bill;
    Priority_Queue PQ;
    int i=1;
    int cnt=0;
    int starvation= 202314102%9;
    cout<<"Options:"<<endl;
    cout<<"--------"<<endl;
    cout<<"1. Insert(Enqueue)"<<endl<<"2.Remove Max(Dequeue)"<<endl<<"3.Peek"<<endl
        <<"4.Update"<<endl<<"5.Find Min"<<endl<<"6.Delete at Index"<<endl<<"7.Print Heap"<<endl<<"0.Exit"<<endl;
    while(1)
    {
        cout<<endl<<"Choice your option: ";
        int c;
        cin>>c;
        if(c==0)
            break;
        if(c==1)
        {
            cout<<"Press Q to exit"<<endl;
            while(1)
            {
                cout<<"Enter Customer "<<i<<":"<<endl;
                string name;
                int amount;
                cout<<"Name: ";
                cin>>name;
                if(name=="Q")
                    break;
                cout<<"Amount: ";
                cin>>amount;

                PQ.Enqueue(name,amount,i);
                i++;
            }
        }
        else if(c==2)
        {
            cout<<endl;
            if(cnt>=starvation && cnt%starvation==0)
            {
                PQ.Delete_min();
            }
            else
            {
                bill b=PQ.Dequeue();
                cout<<"Remove the peek customer"<<endl;
                cout<<"------------------------"<<endl;
                cout<<"Name  :  "<<b.name<<endl;
                cout<<"Amount:  "<<b.amount<<endl;
                cout<<"Serial:  "<<b.timestamp<<endl;
            }
            cnt++;
        }
        else if(c==3)
        {
            PQ.peek();
            cout<<endl;
        }
        else if(c==4)
        {
            cout<<"Update customer bill"<<endl;
            cout<<"--------------------"<<endl;
            string nam;
            cout<<"Name: ";
            cin>>nam;
            int am;
            cout<<"Amount: ";
            cin>>am;
            PQ.Update(nam,am);
            cout<<endl;
        }
        else if(c==5)
        {
            cout<<"Minimum elements index: ";
            cout<<PQ.Find_min()<<endl;
        }
        else if(c==6)
        {
            cout<<"Delete at index i"<<endl;
            cout<<"-----------------"<<endl;
            int id;
            cout<<"Index: ";
            cin>>id;

            PQ.Delete(id);
        }
        else if(c==7)
        {
            PQ.print_heap();
            cout<<endl;
        }
    }

}
