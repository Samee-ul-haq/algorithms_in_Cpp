#include <iostream>
#include <vector>
#include <algorithm> 
using namespace std;
int partition(vector<int>& arr, int low, int high) {   
 int pivot = arr[high];  
  int i = (low - 1);   
  for (int j = low; j <= high - 1; j++) {  
      if (arr[j] <= pivot) {         
   i++;           
 swap(arr[i], arr[j]);
        }    
}    swap(arr[i + 1], arr[high]);   
 return (i + 1);
}
int quickSelect(vector<int>& arr, int low, int high, int k_index) {   
 if (low <= high) { 
int pivotIndex = partition(arr, low, high);  
      if (pivotIndex == k_index) {     
       return arr[pivotIndex];   
     }     
   if (pivotIndex > k_index) {  
          return quickSelect(arr, low, pivotIndex - 1, k_index);   
     }     
   return quickSelect(arr, pivotIndex + 1, high, k_index);   
 }
 return -1; 
}
int main() {  
  vector<int> arr = {10, 4, 5, 8, 6, 11, 26, 3};   
 int n = arr.size();    
   int k = 3;   
int k_index = k - 1;  
      int result = quickSelect(arr, 0, n - 1, k_index);  
  cout << "\n--- Quickselect Algorithm ---" << endl;  
  cout << "The " << k << "rd smallest element is: " << result << endl;   
k = 1;  
  k_index = k - 1;
    result = quickSelect(arr, 0, n - 1, k_index);
    cout << "The " << k << "st smallest element is: " << result << endl;  
  return 0;
}
