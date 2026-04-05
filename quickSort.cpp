#include<iostream>
#include<vector>
using namespace std;

int partition(vector<int>&arr,int i,int n){
    int x =arr[i];
    int p=i;

    for(int j=i+1;j<n;j++){
        if(arr[j]<=x){
            p++;
            swap(arr[p],arr[j]);
        }
    }
    swap(arr[p],arr[i]);
    return p;
}
void quickSort(vector<int>&arr,int l,int r){
    if(l==r) return;

   int m=partition(arr,l,r);
   quickSort(arr,l,m);
   quickSort(arr,m+1,r);

}

int main(){
 vector<int>arr={4,5,7,9,89,65,34,21,2,1,3};
 int n=arr.size();
 int l=0,r=n-1;
    quickSort(arr,l,r);

    for(int i=0;i<n;i++)
    cout<<arr[i]<<" ";

}