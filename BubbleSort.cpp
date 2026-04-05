#include<iostream>
#include<vector>
using namespace std;
int main(){
    vector<int>arr(5);
    cout<<"Enter array";
    for(int i=0;i<5;i++)
        cin>>arr[i];

        int n=arr.size();
        bool flag=false;
    for(int i=0;i<n;i++){
        for(int j=0;j<n-1;j++){
            if(arr[j]>arr[j+1]){
                swap(arr[j+1],arr[j]);
                flag=true;
            }
        }
        if(!flag) break;
    }
    for(int i=0;i<n;i++)
        cout<<arr[i]<<" ";

        return 0;
}