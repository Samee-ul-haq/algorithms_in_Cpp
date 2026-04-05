#include<iostream>
#include<vector>
using namespace std;

 

//The core intuition behind the Selection Sort algorithm is to repeatedly find the absolute
//smallest item from the unsorted part of a list and move it to the sorted part.
//Find the Smallest
//Move it to the Front

 void selectionsort(vector<int>&arr,int low){
    if(arr.size()==low) return;

    int miniInd=low;
    for(int i=low+1;i<arr.size();i++){
        if(arr[i]<arr[miniInd])
            miniInd=i;
    }
    swap(arr[miniInd],arr[low]);
     selectionsort(arr,low+1);
 }
int main(){
vector<int>arr={1,5,3,2,77,8,33,6,7};

    selectionsort(arr,0);

    for(int i=0;i<arr.size();i++)
        cout<<arr[i]<<" ";
}