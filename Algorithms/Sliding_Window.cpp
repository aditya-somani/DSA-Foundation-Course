//
// Sliding window approach -> majorly used to solve  subarrays questions in O(N);
//
#include "iostream"
#include "vector"
using namespace std;

int slidingWindow(vector<int> &nums){
    int r=0,l=0,n=nums.size(),ans=0;
    for(;r<n;r++){
        //new elements enters and might make the window invalid
        for(;isWindowInvalid;l++){
            //try to make the window valid again
        }
        ans+=(r-l+1) //r-l+1 is the size of the window
    }
    return ans;
}

//Here sliding window is used to find the string of max. length with distinct characters
int longestSubstrDistinctChars (string s)
{
    vector<bool> v(256,0);
    int second=0,first=0,len=0;
    while(second<s.size()){
        while(v[s[second]]){
            v[s[first]]=0;
            first++;
        }
        v[s[second]]=1;
        len=max(len,second-first+1);
        second++;
    }
    return len;
}

int main(){

}







