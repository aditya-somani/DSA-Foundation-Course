/*
-Priority queues

 -They are an STL container - which implement heap data structure
 -as every element will have some priority
 -Queue where front element will have the highest priority -> either smallest or highest

 Synatax:-
 #include<queue>
 priority_queue<datatype> pq; -> by default it will be a Max Heap

 priority_queue<int> pq1; ->for MaxHeap
 priority_queue<int,vector<int> , greater<int>> pq2; -> for MinHeap

 -Member function of priority Queue
 1.top() - returns the front element
 2.size() - return the size of priority queue
 3.empty() - returns boolean value , if empty or not


#include "iostream"
#include "queue"
using namespace std;

int main(){
//    priority_queue<int> pq;
//    cout<<"Enter the size of Priority Queue : ";
//    int n;cin>>n;
//    cout<<"Enter the elements : ";
//    for (int i = 0; i < n; ++i) {
//        int a;
//        cin>>a;
//        pq.push(a);
//    }
//    cout<<"Largest number is : "<<pq.top()<<endl;
//    cout<<"Number's in decending order : ";
//    while(!pq.empty()){
//        cout<<pq.top()<<" ";
//        pq.pop();
//    }

//    Enter the size of Priority Queue :5
//    Enter the elements :4 100 -1000 55 099
//    Largest number is : 100
//    Number's in decending order : 100 99 55 4 -1000

    priority_queue<int,vector<int>,greater<int>> pq;
    cout<<"Enter the size of Priority Queue : ";
    int n;cin>>n;
    cout<<"Enter the elements : ";
    for (int i = 0; i < n; ++i) {
        int a;
        cin>>a;
        pq.push(a);
    }
    cout<<"Smallest element : "<<pq.top()<<endl;
    cout<<"Elements in ascending order is : ";
    while(!pq.empty()){
        cout<<pq.top()<<" ";
        pq.pop();
    }

//    Enter the size of Priority Queue :5
//    Enter the elements :4 100 -1000 55 099
//    Smallest element : -1000
//    Elements in ascending order is : -1000 4 55 99 100

    return 0;
}

-Questions on Priority Queue

 -1.Given an integer array nums and an integer k, return the kth largest element in the array.
Note that it is the kth largest element in the sorted order, not the kth distinct element.

 -> n-k smallest element = k largest element

 -In this method we don't insert all elements like how we would have typically done
 
int kthlargest(vector<int> a,int n,int k){
    priority_queue<int ,vector<int>,greater<int>> pq; //minheap

    for (int i = 0; i < n; ++i) {
        pq.push(a[i]);
        if (pq.size>k){
            pq.pop();
        }
    }
    return pq.top();
}

 -2.You are given a set of points in a XY plane. You need to find the k closest points to the origin using
manhattan distance.
It is guaranteed that no 2 points will have the same distance from the origin.

 ex:- manhattan distance for (x1,y1) & (x2,y2) = (x1-x2) + (y1-y2)


#include "iostream"
#include "queue"
using namespace std;

vector<pair<int,int>> kClosetPoints(vector<pair<int,int>> pts,int n,int k){
    priority_queue<pair<int,pair<int,int>>> pq; //maxHeap;
    for(auto &pt:pts){
        int distance=pt.first+pt.second;
        pq.push(make_pair(distance, pt));
        if (pq.size()>k){
            pq.pop(); //remove largest pt in k+1 pts
        }
    }
    vector<pair<int,int>> ans(k);
    while(!pq.empty()){
        ans[pq.size()-1]=pq.top().second;
        pq.pop();
    }
    return ans;
}

int main(){
    int n,k;
    cin>>n>>k;
    vector<pair<int,int>> pts(n);
    for(auto &pt:pts){
        cin>>pt.first>>pt.second;
    }
    pts=kClosetPoints(pts,n,k);
    for(auto &pt:pts){
        cout<<pt.first<<" "<<pt.second<<endl;
    }
    return 0;
}

Output:-
6
3
5 3
1 2
3 4
5 6
7 8
9 10
---------
1 2
3 4
5 3
---------

 -3.Given an array of n integer. You are supposed to perform k operation on it. At each operation, the
mallet 2 element of the array are removed from the array, multiplied by each other, and the product i
added back to the array.
Return the larget element of the array after the k operation.
It i guaranteed that at leat one element will remain after the k operation.


#include "iostream"
#include "queue"
#include "vector"
using namespace std;

int largestPoint(vector<int> a,int n,int k){
    priority_queue<int,vector<int>,greater<int>> pq;  //minHeap
    for(auto &x:a){
        pq.push(x);
    }
    while(k--){
        int first=pq.top();
        pq.pop();
        int second=pq.top();
        pq.pop();
        int product=first*second;
        pq.push(product);
    }
    while(pq.size()>1){
        pq.pop();
    }
    return pq.top();
}

int main(){
    int n,k;
    cin>>n>>k;
    vector<int> a(n);
    for(auto &x:a){
        cin>>x;
    }
    cout<<"Largest point : "<<largestPoint(a,n,k)<< endl;
}

Output:-
5 3
2 4 3 1 5
Largest point : 20

 -4.Given a character array tak, repreenting the tak a CPU need to do, where each letter repreent a
different tak. Tak could be done in any order. Each tak i done in one unit of time. For each unit of time,
the CPU could complete either one tak or jut be idle.
However, there i a non-negative integer n that repreent the cooldown period between two ame tak
(the ame letter in the array), that i that there mut be at leat n unit of time between any two ame tak.
Return the leat number of unit of time that the CPU will take to finih all the given tak.


#include "iostream"
#include "queue"
#include "vector"
#include "unordered_map"
using namespace std;

int leastInterval(vector<char> tasks,int n){

    //1.Count the frequency of task
    unordered_map<char,int> taskFreq;
    for(auto t:tasks){
        taskFreq[t]++;
    }

    //2.Insert Freq into max heap
    priority_queue<int> pq;
    for(auto ele:taskFreq){
        pq.push(ele.second);
    }

    //3.Finding time until pq is empty
    int totalTime=0;
    while(!pq.empty()){
        vector<int> temp;
        //looping one time frame = n+1 units of time
        for(int i=0;i<=n;i++){

            if (!pq.empty()){
                int freq=pq.top();
                pq.pop();

                if (freq>1){
                    temp.push_back(freq-1); //adding remaining tasks in the temporary vector
                }
            }

            totalTime++;

            if (pq.empty() && temp.empty()){
                return totalTime; //all tasks have been executed
            }
        }
        for(auto t:temp){
            pq.push(t);  //adding back remaining tasks from temp
        }

    }
    return totalTime;
}

int main(){
    int n,cooldown;
    cin>>n>>cooldown;
    vector<char> tasks(n);
    for (int i = 0; i < n; ++i) {
        cin>>tasks[i];
    }

    int leastTime = leastInterval(tasks,cooldown);
    cout<<"Least number of units of time is : "<<leastTime;
}

Output:-
7 2
A A A A B B B
Least number of units of time is : 10

 -------------------------------------------------------------------------------------------------
 -**IMP**
-5. Given a stream of integers, find the median of the stream using two priority queues.

 */
#include <iostream>
#include <queue>

using namespace std;

class MedianFinder {
private:
    priority_queue<int> maxHeap; // stores the lower half of the stream
    priority_queue<int, vector<int>, greater<int>> minHeap; // stores the upper half of the stream

public:
    void addNum(int num) {
        if (maxHeap.empty() || num <= maxHeap.top()) {
            maxHeap.push(num);
        } else {
            minHeap.push(num);
        }

        // balance the heaps
        if (maxHeap.size() > minHeap.size() + 1) {
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        } else if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
    }

    double findMedian() {
        if (maxHeap.size() == minHeap.size()) {
            return ((maxHeap.top() + minHeap.top()) / 2.0);
        } else {
            return (maxHeap.top());
        }
    }
};

int main() {
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << mf.findMedian() << endl; // Output: 1.5
    mf.addNum(3);
    cout << mf.findMedian() << endl; // Output: 2
    mf.addNum(4);
    mf.addNum(5);
    mf.addNum(6);
    cout << mf.findMedian() << endl; // Output: 3.5
    mf.addNum(7);
    cout << mf.findMedian() << endl; // Output: 4

    return 0;
}













