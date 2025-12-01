#include <iostream>
#include <cstring>
using namespace std;

#define MAX_SIZE 100

// Bill class representing a customer's bill
class Bill {
public:
    char name[50];   // Customer's name
    int amount;    // Bill amount
    int timestamp; // Timestamp to handle tie-breaking

    // Default constructor
    Bill() {
        strcpy(this->name, "");
        this->amount = 0;
        this->timestamp = 0;
    }

    // Parameterized constructor
    Bill(char name[50], int amount = 0, int timestamp = 0){
        strcpy(this->name, name);
        this->amount = amount;
        this->timestamp = timestamp;
    }
};

// Priority Queue class
class PriorityQueue {
private:
    Bill heap[MAX_SIZE]; // Array for the max-heap
    int size_;            // Current number of elements in the heap

    // Utility function to swap two bills
    void swap_(Bill& a, Bill& b) {
        Bill temp = a;
        a = b;
        b = temp;
    }

    // Heapify up to maintain max-heap property
    void heapifyUp(int index)
    {
        if(index==1)
            return;
        if(heap[index].amount > heap[index/2].amount)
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

    // Heapify down to maintain max-heap property
    void heapifyDown(int index) {
        if(index==size_)
        {
            return;
        }
        if(heap[2*index].amount>heap[2*index+1].amount)
        {
            if(heap[index].amount<heap[2*index].amount)
            {
                swap(heap[index],heap[2*index]);
                heapifyDown(2*index);
            }

        }
        else if(heap[2*index].amount<heap[2*index+1].amount)
        {
            if(heap[index].amount<heap[2*index+1].amount)
            {
                swap(heap[index],heap[2*index+1]);
                heapifyDown(2*index+1);
            }
        }
        else
        {

        }
    }

public:
    // Constructor
    PriorityQueue() {
        size_ = 0;
    }

    // Add a bill to the priority queue
    void addBill(char nam[], int amnt, int i) {
        heap[++size_] = Bill(nam,amnt,i);

        heapifyUp(size_);

    }

    // Process the highest-priority bill
    void processBill() {

    }

    // Peek the highest-priority bill
    void peekBill() {
        cout<<heap[1].amount;

    }
    int extract_max()
    {
        int a=heap[1].amount;
        swap(heap[1],heap[size_]);
        size_--;
        heapifyUp(size_);
        return a;

    }
    void printArray()
    {
        for(int i=1;i<=size_;i++)
        {
            cout<<heap[i].name<<" "<<heap[i].amount<<" "<<heap[i].timestamp<<endl;
        }
    }
};

int main() {
    PriorityQueue pq;

    // Simulate timestamps
    int timestamp = 0;

    // Add bills
    pq.addBill("Alice", 200, timestamp++);
    pq.addBill("Bob", 100, timestamp++);
    pq.addBill("Charlie", 300, timestamp++);
    pq.addBill("Dave", 200, timestamp++);

    // Peek the highest-priority bill
    //pq.peekBill();
    //pq.printArray();
    int i=1;
    while(i<=4)
    {
        cout<<pq.extract_max()<<endl;
        i++;
    }
    // Process bills
    pq.processBill();
    pq.processBill();
    pq.processBill();
    pq.processBill();

    // Try to process an empty queue
    pq.processBill();

    return 0;
}
