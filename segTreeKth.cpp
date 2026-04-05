#include<iostream>
#include<vector>
#include<limits>
using namespace std;

struct segtree{
    int size;
    vector<int>values;

    int NEUTRAL_ELEMENT=INT_MIN;

    int merge(int a,int b){
        return max(a,b);
    }
    // int single(int v){
       
    // }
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
    int calc(int k,int l,int x,int lx,int rx){
        if(values[x]<k) return -1;
        if(rx<=l) return -1;
        if(rx-lx ==1) return lx;
        
        int m=(lx+rx)/2;
        int left_child_max=values[2*x+1];
        

        int res=calc(k,l,2*x+1,lx,m);
        if(res!=-1) return res;
        
         return calc(k,l,2*x+2,m,rx);
    }
    int calc(int k,int l){
        return calc(k,l,0,0,size);
    }
    
    void build(vector<int>&a,int x,int lx,int rx){
        if(rx-lx==1){
            if(lx<(int)a.size()){
                values[x]=a[lx];
            }
            return;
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

    int n,m;
    cin>>n>>m;
    segtree st;

    st.create(n);
    vector<int>a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    st.build(a);
    while(m--){
        int op;
        cin>>op;
        if(op==1){
            int i,v;
            cin>>i>>v;
            st.set(i,v);
        }
        if(op==2){
            int x,l;
            cin>>x>>l;
            if(st.values[0]<x){
                cout<<-1<<"\n";
            }
            else{
              cout<<st.calc(x,l)<<"\n";
            }
        }
    }
    return 0;
}