#include<iostream>
using namespace std;

int DAC(int n,int m){
    if(m == 0) return 1;
   int half = DAC(n,m/2);
   if(m%2 == 0) return half*half;
   return n*half*half;

}
int main(){

    int num1,num2;
    cin>>num1>>num2;
    int power;
    power = DAC(num1,num2);
    cout<<power;

    return 0;
}