/*

 -And with that I have completed questions on Heaps , most of them revolved around only few things i.e. heapify and removal
 and one thing that I think is quite important is that you revise all these concepts of Heaps , heapify , removal and
 Heap Sort .

 -DO make sure to do revision ,

 -Have a good day ahead!!


-Questions on Heaps data structure

-1.Given two binary max Heaps as arrays , the task is to merge the given Heaps

 -This is a good example of how to do heapify with 0-based indexing because that is what is generally used
 left=2*curr+1;
 right=2*curr+2;

void heapify(vector<int> &arr,int size,int curr){
    //loop
    while(2*curr+1<size){
        int left=2*curr+1;
        int right=2*curr+2;
        int maxc=left;
        if(2*curr+2<size && arr[right]>arr[maxc]){
            maxc=right;
        }
        if(arr[curr]>=arr[maxc]){
            return;
        }
        swap(arr[curr],arr[maxc]);
        curr=maxc;
    }

}

vector<int> mergeHeaps(vector<int> &a, vector<int> &b, int n, int m) {
    vector<int> ans;
    for(int ele:a){
        ans.push_back(ele);
    }
    for(int ele:b){
        ans.push_back(ele);
    }
    int size=n+m;
    for(int i=(size/2)-1;i>=0;i--){
        heapify(ans,size,i);
    }
    return ans;
}

-2.Given an array arr[] and an integer K where K is smaller than size of array, the task is to find the Kth smallest
 element in the given array. It is given that all array elements are distinct.

Note :-  l and r denotes the starting and ending index of the array.

void heapify(int arr[],int size,int curr){
    while(2*curr+1<size){
        int left=2*curr+1;
        int right = 2*curr+2;
        int minh=left;
        if(2*curr+2<size && arr[right]<arr[left]){
            minh=right;
        }
        if(arr[curr]<=arr[minh]){
            return;
        }
        swap(arr[curr],arr[minh]);
        curr=minh; //Remember it you @#!@##!#
    }
}

void remove(int arr[],int &size){
    arr[0]=arr[size-1];
    size--;
    heapify(arr,size,0);
}

// arr : given array
// l : starting index of the array i.e 0
// r : ending index of the array i.e size-1
// k : find kth smallest element and return using this function

int kthSmallest(int arr[], int l, int r, int k) {
    //minHeap k times
    //1. Create min Heap
    int size=r-l+1;
    for(int i=(r-1)/2;i>=l;i--){ //This was one the mistake I was doing again and again
    //I was starting my array from (r/2)-1 but the correct was from (r-1)/2
        heapify(arr,size,i);
    }
    //remove k-1 elements
    k-=1;
    while(k--){
        remove(arr,size);
    }
    return arr[0];
}

-3.Given an array A[] of N positive integers and two positive integers K1 and K2. Find the sum of all elements
between K1th and K2th smallest elements of the array. It may be assumed that (1 <= k1 < k2 <= n).

 See it's example to understand the question!

 Link :- https://www.geeksforgeeks.org/problems/sum-of-elements-between-k1th-and-k2th-smallest-elements3133/1

 -Make Min Heap
 -Remove k1 elements , so that you can element that is after it as , you need that only
 -One by one remove elements and add to sum , (k2-k1-1) times

void heapify(long long arr[], long long n, long long curr){
    while(2*curr+1<n){
        long long left=2*curr+1;
        long long right = 2*curr+2;
        long long minh=left;
        if(2*curr+2<n && arr[right]<arr[minh]){
            minh=right;
        }
        if(arr[curr]<=arr[minh]){
            return;
        }
        swap(arr[minh],arr[curr]);
        curr=minh;
    }
}

int remove(long long a[],long long &n){  //This is the mistake I did that
//even though I was chnaging value of n , I was still passing it by value and not
//by reference .

    long long toRemove = a[0];
    a[0]=a[n-1];
    n--;
    heapify(a,n,0);
    return toRemove;
}

long long sumBetweenTwoKth( long long a[], long long n, long long k1, long long k2)
{
    //1.Create minHeap
    for(long long i=(n/2)-1;i>=0;i--){
        heapify(a,n,i);
    }

    long long sum=0;
    long long elements=k2-k1-1;
    long long k=k1;

    //2.Remove k1 elements
    while(k--){
        remove(a,n);
    }

    //3.Calculate sum by removing elements
    while(elements--){
        sum += remove(a,n);
    }

    return sum;
}
*/







