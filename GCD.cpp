#include<iostream>
using namespace std;

int gcd(int n,int m){  
  if(n==0)return m;  
  if(m==0)return n;  
  if(n<m)gcd(m%n,n);   
 else gcd(m,n%m);
}
int main(){
int n,m;
cout<<"Enter two numbers"<< endl;
cin>>n>>m;
int numGCD=gcd(n,m);
cout<<numGCD;
return 0;
}