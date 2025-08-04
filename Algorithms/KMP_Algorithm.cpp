/*

 This Algo called KMP is used to find the longest prefix and suffix and also used for string matching



 */
#include "iostream"
#include "vector"
#include "string"
using namespace std;

int lps(string str) {
    int si=str.size();
    vector<int> v(si);
    int p=0,s=1;
    while(s<si){
        if(str[p]==str[s]){
            v[s]=p+1;
            p++;s++;
        }
        else{
            //either its value in vector is zero or not
            if(p==0){
                v[s]=0;
                s++;
            }
            else{
                p=v[p-1];
            }
        }
    }
    return v[si-1];  //The value at the end gives the longest Prefix and suffix size;
}

int main(){

}




