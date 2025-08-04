/*
-The concept of Binary Tree is important for understanding Heaps , so do a revision of them before jumping on Heaps
 Do remember that here we are talking about Binary Tree and not Binary Search Tree

-Binary Heap - TRee based data structure which some rules which must be followed then that tree will be called Binary Heap
             - 1.Binary tree which is complete binary tree
             - 2.Can be either
                -Min Heap - every parent node value is smaller than its child node
                -Max Heap - every parent node value is larger than its child node

-Representation of heap using an array

 RULES:- (It's indexing starts from 1 not 0)
    1. root node will be at index 1
    2. for node at index i ,
        -left child -> at index "2*i"
        -right child -> at index "2*i+1"
    3. for node at index i ,
        -parent node -> at index "i/2"

 -Height of complete Binary Tree = logn

-Insertion in a min heap or max heap
 -In worst case -> O(logn)
 -In best case -> O(1)

-*Note: Your array-based heap implementation starts from index 1 (`minHeap[1]` is the root), and the value `-1` is used at
index `0` for convenience.

#include "iostream"
using namespace std;

const int n = 1e3;

// Function to insert a value into a min heap
void insertMinHeap(int heap[], int &size, int val) {
    size++;
    heap[size] = val; // Insert the new value at the end of the heap
    int curr = size;

    // Heapify: Move the newly inserted element up to maintain the min-heap property
    while (curr / 2 > 0 && heap[curr / 2] > heap[curr]) {
        swap(heap[curr / 2], heap[curr]); // Swap with the parent if the heap property is violated
        curr = curr / 2;
    }
    return;
}

// Function to insert a value into a max heap
void insertMaxHeap(int heap[], int &m, int val) {
    m++;
    heap[m] = val; // Insert the new value at the end of the heap
    int curr = m;

    // Heapify: Move the newly inserted element up to maintain the max-heap property
    while (curr / 2 > 0 && heap[curr / 2] < heap[curr]) {
        swap(heap[curr / 2], heap[curr]); // Swap with the parent if the heap property is violated
        curr = curr / 2;
    }
    return;
}

// Function to display the heap
void display(int arr[], int size) {
    for (int i = 1; i <= size; ++i) { // Start from index 1 as index 0 is not used in your implementation
        cout << arr[i] << " ";
    }
    cout << endl;
    return;
}

int main() {
    // Initialize a min heap with some values
    int minHeap[n] = {-1, 10, 20, 30, 40, 50};
    int size = 5; // Initial size of the min heap
    int value = 5; // Value to be inserted

    // Insert the new value into the min heap
    insertMinHeap(minHeap, size, value);
    cout << "Min Heap is : ";
    // Display the min heap after insertion
    display(minHeap, size);

    // Initialize a max heap with some values
    int maxHeap[n] = {-1, 60, 50, 40, 30, 20, 10, 5};
    int msize = 7; // Initial size of the max heap
    int val = 100; // Value to be inserted

    // Insert the new value into the max heap
    insertMaxHeap(maxHeap, msize, val);
    cout << "Max Heap is : ";
    // Display the max heap after insertion
    display(maxHeap, msize);

    return 0;
}

Output:-
Min Heap is : 5 20 10 40 50 30
Max Heap is : 100 60 40 50 20 10 5 30

-Deletion in Heap -> only root node can be deleted -> time complexity = O(logn) i.e. height of the binary tree
 Steps :- 1. Swap root and last node
        - 2. Find the minChild = min(leftChild , rightChild) of new root node -> swap if doesn't follow rules of minHeap
        - 3. In MaxHeap -> find maxchild = max(leftChild , righChild ) and swap if violate the rules of maxHeap

#include "iostream"
using namespace std;
int const n=1e3;

void deleteMinHeap(int heap[],int& size){
    swap(heap[1],heap[size]);
    size--;
    int curr=1;
    while(curr*2 <= size && curr*2+1 <=size){
        if (heap[curr] > min(heap[curr*2],heap[curr*2+1])){
            if (heap[curr*2]>heap[curr*2+1]){
                swap(heap[curr],heap[curr*2+1]);
                curr=curr*2+1;
            }else{
                swap(heap[curr],heap[curr*2]);
                curr=curr*2;
            }

        }
    }
    return;
}

void display(int heap[],int size){
    for (int i = 1; i <= size; ++i) {
        cout<<heap[i]<<" ";
    }
    cout<<endl;
    return;
}

int main(){
    int minHeap[n]={-1,5,10,20,30,40,50,60};
    int size=7;
    //only deleting the root node i.e. 5 is possible
    deleteMinHeap(minHeap,size);
    cout<<"Heap is: ";
    display(minHeap,size);
    return 0;
}

-Heapify - arranging nodes in correct order so that they follow the properties of minHeap or maxHeap
-Properties of Binary Tree -> leaf node starts from (n/2+1)
                           -> then with this we can say that our last non-leaf node -> parent node is present at n/2;



#include "iostream"
using namespace std;
int const n=1e3;

void heapify(int arr[],int &size,int curr){
    while(2*curr<=size){
        int leftChild=2*curr;
        int rightChild=2*curr+1;
        int minChild = leftChild; //by default we took leftChild as minChild

        if (rightChild<=size && arr[rightChild]<arr[minChild]){
            minChild=rightChild;
        }

        if (arr[minChild]>=arr[curr]){
            return;
        }
        swap(arr[minChild],arr[curr]);
        curr=minChild;
    }
}

int main(){
    int arr[n]={-1,60,10,80,50,5,20,70};
    int size=7;
    for (int i = size/2; i >0 ; --i) {
        // i -> parent node
        heapify(arr,size,i);
    }
    cout<<"Heapified array is : ";
    for (int i = 1; i <= size; ++i) {
        cout<<arr[i]<<" ";
    }cout<<endl;
}

Output:-
Heapified array is : 5 10 20 50 60 80 70

-Same way you can perform heapify for maxHep , just you need to find maxChild and check if it is greater than its child
 nodes or not.

 -Now , we are gonna learn about Heap Sort , I am putting it in a separate file as it comes under Sorting Algorithm
 , here is the main idea behind it :-

 -Based on the concept of Heaps
 i.e. if deleting element from minHeap -> we get min. element
 and if deleting element from maxHeap -> we get max. element

 Here is  the code and logic behind it :-

 -Time complexity -> O(nlogn) , logn -> heapify and n-> deleting the node

Steps:-
 1.Convert the array into heap data structure using heapify
 2.One by one delete the root node of the heap and replace it with the last node in the heap and then heapify the root
 of the root of the heap . Repeat this process till the size of the heap is greater than 1.


#include "iostream"
using namespace std;
int const n=1e3;

void heapify(int arr[],int n,int curr){

    while(2*curr<= n){
        int leftChild=2*curr;
        int rightChild=2*curr+1;
        int maxChild=leftChild;
        if (rightChild<=n && arr[rightChild]>arr[maxChild]){
            maxChild=rightChild;
        }
        if (arr[maxChild]<=arr[curr]){
            return;
        }
        swap(arr[maxChild],arr[curr]);
        curr= maxChild;
    }
}

void remove(int arr[],int &size){
    swap(arr[1],arr[size]);
    size--;
    heapify(arr,size,1);

}

void heapSort(int arr[],int n){
    //1.heapify the array
    for (int i = n/2; i > 0 ; --i) {
        heapify(arr,n,i);
    }
    //2.Keep deleting elements from maxHeap until size becomes zero
    while(n>0){
        remove(arr,n);
    }
    return;
}

int main(){
    int arr[n]={-1,60 ,10 ,80 ,50 ,5 ,20,70};
    int size = 7;
    heapSort(arr,size);
    cout<<"Sorted array using HeapSort is : ";
    for (int i = 1; i <= size; ++i) {
        cout<<arr[i]<<" ";
    }
    return 0;
}

Output:-
Sorted array using HeapSort is : 5 10 20 50 60 70 80

*/









