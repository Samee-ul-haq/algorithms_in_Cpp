#include<iostream>
#include<vector>

//Heap sort is a comparison-based sorting algorithm that uses a binary heap data structure..
//transform the list of items into a max-heap...
using namespace std;
    void heapify(vector<int>&arr,int i,int ind){
        int l=2*i+1;
        int r=2*i+2;
        int largest=i;

        if(ind>=l && arr[largest]<arr[l]) largest=l;
        if(ind>=r && arr[largest]<arr[r]) largest=r;

        if(i!=largest){
            swap(arr[i],arr[largest]);
            heapify(arr,largest,ind);
        }    
    }
    void heapSort(vector<int>&arr){
        int ind=arr.size()-1;

        while(ind>0){
            swap(arr[ind],arr[0]);
            ind--;
            heapify(arr,0,ind);
        }
    }
int main(){
    vector<int>arr={6,5,3,88,1,31,99,44};
    int n=arr.size();

    for(int i=(n/2)-1;i>=0;i--)
      heapify(arr,i,n-1);

        heapSort(arr);

      for(int i=0;i<n;i++)
      cout<<arr[i]<<"  ";
}