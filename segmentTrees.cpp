#include<iostream>
#include<vector>
#include<limits>
using namespace std;

struct item{
    long long seg,pref,suf,sum;
};

struct segtree{
    int size;
    vector<item>values;
    item NEUTRAL_ELEMENT={0,0,0,0};

    item merge(item a,item b){
        return{
            max(a.seg,max(b.seg,a.suf+b.pref)),
            max(a.pref,a.sum+b.pref),
            max(b.suf,b.sum+a.suf),
            a.sum+b.sum
        };
    }
    item single(int v){
        if(v>0){
            return {v,v,v,v};
        }else{
            return {0,0,0,v};
        }
    }
    void create(int n){
        size=1;
        while(size<n) size=size*2;
        values.resize(size*2);
    }
    void set(int i,int v,int x,int lx,int rx){
        if(rx-lx==1) {
            values[x]=single(v);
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
    item calc(int l,int r,int x,int lx,int rx){
        if(lx>=l && rx<=r) return values[x];
        if(rx<=l || lx>=r) return NEUTRAL_ELEMENT;

        int m=(lx+rx)/2;
        item min1=calc(l,r,2*x+1,lx,m);
        item min2=calc(l,r,2*x+2,m,rx);

        return merge(min1,min2);
    }
    item calc(int l,int r){
        return calc(l,r,0,0,size);
    }
    
    void build(vector<int>&a,int x,int lx,int rx){
        if(rx-lx==1){
            if(lx<(int)a.size()){
                values[x]=single(a[lx]);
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
    cout<<st.calc(0,n).seg<<"\n";

    while(m--){
            int i,v;
            cin>>i>>v;
            st.set(i,v);
        cout<<st.calc(0,n).seg<<"\n";
    }
    return 0;
}