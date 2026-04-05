#include<iostream>
#include<vector>
using namespace std;
bool binarySearch(vector<int>& arr,int num){
    int left=0,right=arr.size()-1;
    bool found=false;
    while(left<=right){
        int mid =(left+right)/2;
        if(arr[mid]==num) {
            found =true;
            break;
        }
        else if(arr[mid] >num) right=mid-1;
        else left=mid+1;
    }return found;
}
int main(){
    vector<int>arr={1,2,3,4,6,9,23};
    int n;
    cout<<"Enter the number";
    cin>>n;
    bool found = false;
    found=binarySearch(arr,n);

    if(found) cout<<"Number found";
    else cout<<"Number not in array";

    return 0;
}