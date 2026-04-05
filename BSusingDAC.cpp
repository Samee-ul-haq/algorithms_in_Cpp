#include<bits/stdc++.h>
using namespace std;
int binarySearch(vector<int>&nums,int &target,int low,int high){    if(low>high)return -1; 
   int mid=low+(high-low)/2; 
   if(nums[mid]==target)return mid;  
  int ans=-1;    if(nums[mid]<target)ans=binarySearch(nums,target,mid+1,high);    else ans=binarySearch(nums,target,low,mid-1);   
 return ans;
}
int main(){  
  cout<<"Enter the number of elements"<<endl; 
   int n;
    cin>>n;   
 cout<<"Enter the elements"<<endl; 
   vector<int>nums;   
 for(int i=0;i<n;i++){   
    int num;     
  cin>>num; 
      nums.push_back(num); 
   }    cout<<"Enter the target element"<<endl;   
 int target;    
cin>>target;   
 cout<<binarySearch(nums,target,0,n-1);
}