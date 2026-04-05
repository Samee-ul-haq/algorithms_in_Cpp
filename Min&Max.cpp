#include <iostream>
#include <algorithm>
 #include <vector>
using namespace std;
 Pair {    int min;    int max;};
Pair findMinMax(const vector<int>& arr, int low, int high) {    
Pair result, left, right;   
 int mid;   
    if (low == high) {     
   result.min = arr[low];  
      result.max = arr[low]; 
       return result;   
 }
if (high == low + 1) {      
  if (arr[low] < arr[high]) {
            result.min = arr[low];   
         result.max = arr[high];    
    } else {      
      result.min = arr[high];   
         result.max = arr[low];      
  }     return result; 
   }
mid = (low + high) / 2;   
 left = findMinMax(arr, low, mid);
    right = findMinMax(arr, mid + 1, high);    
   result.min = min(left.min, right.min);  
  result.max = max(left.max, right.max);    return result;}

  int main() {  
  vector<int> arr = {1000, 11, 445, 1, 330, 3000, -5, 50};
    int n = arr.size();  
  Pair minmax = findMinMax(arr, 0, n - 1); 
   cout << "--- Min/Max Algorithm ---" << endl;   
 cout << "Minimum element is: " << minmax.min << endl;
    cout << "Maximum element is: " << minmax.max << endl;
    return 0;
}
