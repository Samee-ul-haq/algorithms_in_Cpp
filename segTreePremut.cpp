#include<iostream>
#include<vector>
#include<limits>
using namespace std;

struct segtree{
    int size;
    vector<int>values;
    int NEUTRAL_ELEMENT=0;

    int merge(int a,int b){
        return a+b;
    }
    void create(int n){
        size=1;
        while(size<n) size=size*2;
        values.resize(size*2);
    }
    void set(int i,int v,int x,int lx,int rx){
        if(rx-lx==1) {
            values[x]=v;
            return;
        }
        int m=(lx+rx)/2;

       if(i<m){
         set(i,v,2*x+1,lx,m);
       }else{
         set(i,v,2*x+2,m,rx);
       } 
       values[x]=merge(values[2*x+1],values[2*x+2]);
       return;
    }
    void set(int i,int v){
     set(i,v,0,0,size);
    }
    int calc(int k,int x,int lx,int rx){
        if(rx-lx==1){
         return lx;
        }
        int m=(lx+rx)/2;  

        int ans1=calc(k,2*x+1,lx,m);
        int ans2=calc(k,2*x+2,m,rx);
        
        return ans1+ans2;

    }
    int calc(int k){
        return calc(k,0,0,size);
    }
    void build(vector<int>&a,int x,int lx,int rx){
        if(rx-lx==1){
            values[x]=0;
        }
        int m=(lx+rx)/2;
        build(a,2*x+1,lx,m);
        build(a,2*x+2,m,rx);
        values[x]=merge(values[2*x+1],values[2*x+2]);
    }
    void build(vector<int>&a){
        build(a,0,0,size);
    }
    
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin>>n;
    segtree st;

    st.create(2*n);
    vector<int>a(2*n);
    for(int i=0;i<2*n;i++){
        cin>>a[i];
    }
    st.build(a);
    vector<int>ans(n);
    for(int i=0;i<2*n;i++){
        int num=st.calc(i);
        ans[i]=num;
    }

     for(int i=0;i<n;i++)
      cout<<ans[i]<<" ";

      cout<<"\n";
     
    return 0;
}