#include<iostream>
#include<vector>

//The key to its stability lies in the merge operation. 
//When comparing elements from the two sub-arrays, if the elements are equal, 
//the algorithm is designed to take the element from the left sub-array first.

using namespace std;
void merge(vector<int>& arr,int l,int mid,int r){
    int n1 = mid-l+1;
    int n2 = r-mid;

    vector<int>temp1(n1),temp2(n2);

    for(int i=0;i<n1;i++) temp1[i]=arr[l+i];
    for(int i=0;i<n2;i++) temp2[i]=arr[mid+i+1];

    int i=0,j=0,k=l;

    while(i<n1 && j<n2){
        if(temp1[i]<=temp2[j])
          arr[k++]=temp1[i++];

          else arr[k++]=temp2[j++];
    }
    while(i<n1) arr[k++]=temp1[i++];
    while(j<n2) arr[k++]=temp2[j++];
}
void sort(vector<int>& arr,int l,int r){
    if(l < r){
        int mid= (l+r)/2;

        sort(arr,l,mid);
        sort(arr,mid+1,r);

        merge(arr,l,mid,r);
    }
}

int main(){
    vector<int>arr = {1,4,7,24,9,5,6,2,44,3};
    int n =arr.size();

    sort(arr,0,n-1);
    
    for(int i=0;i<n;i++)
    cout<<arr[i]<<" ";
    return 0;
}