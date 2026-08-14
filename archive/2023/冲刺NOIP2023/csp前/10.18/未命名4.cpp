#include <cstdio>
#include <cstring> 
#include <algorithm>   
#include <iostream>
#define N 100008  
#define ll long long  
#define lson now<<1 
#define rson now<<1|1 
#define setIO(s) freopen(s".in","r",stdin)
using namespace std; 
int a[N],n,m;                   
struct data { 
    int len;   
    ll sum,add,sumh,tag,addh;  
}s[N*6];             
void pushup(int now) { 
    s[now].sum=s[lson].sum+s[rson].sum;    
    s[now].sumh=s[lson].sumh+s[rson].sumh;   
}      
void mark_adh(int now,ll v,int t) {  
    s[now].addh+=v;   
    if(t) s[now].sumh+=v*s[now].len;    
}
void mark_add(int now,ll v) {       
    if(s[now].tag) {   
        mark_adh(now,-v*s[now].tag,0);    
    }
    s[now].add+=v;    
    s[now].sum+=1ll*s[now].len*v;                    
} 
void mark_tag(int now,ll v) { 
    s[now].tag+=v;      
    s[now].sumh+=s[now].sum*v;   
}
void pushdown(int now) {  
    if(s[now].add) {  
        mark_add(lson,s[now].add); 
        mark_add(rson,s[now].add);   
        s[now].add=0; 
    }  
    if(s[now].addh) {  
        mark_adh(lson,s[now].addh,1);  
        mark_adh(rson,s[now].addh,1); 
        s[now].addh=0; 
    }  
    if(s[now].tag) {   
        mark_tag(lson,s[now].tag); 
        mark_tag(rson,s[now].tag); 
        s[now].tag=0;  
    }
}
void build(int l,int r,int now) { 
    s[now].len=r-l+1;     
    if(l==r) { 
        s[now].sum=a[l]; 
        s[now].sumh=a[l];  
        return;
    }
    int mid=(l+r)>>1; 
    build(l,mid,lson);
    build(mid+1,r,rson);
    pushup(now); 
}
void update(int l,int r,int now,int L,int R,int v) { 
    if(l>=L&&r<=R) { 
        mark_add(now,v);  
        return; 
    } 
    pushdown(now); 
    int mid=(l+r)>>1;  
    if(L<=mid)  update(l,mid,lson,L,R,v); 
    if(R>mid)   update(mid+1,r,rson,L,R,v);   
    pushup(now); 
}
ll query(int l,int r,int now,int L,int R) {   
    if(l>=L&&r<=R) { 
        return s[now].sumh; 
    } 
    pushdown(now); 
    int mid=(l+r)>>1;     
    ll re=0;
    if(L<=mid)  re+=query(l,mid,lson,L,R); 
    if(R>mid)   re+=query(mid+1,r,rson,L,R);  
    return re;  
}     
int main() {   
    // setIO("input");    
    // freopen("de.out","w",stdout); 
    scanf("%d%d",&n,&m);  
    for(int i=1;i<=n;++i) { 
        scanf("%d",&a[i]);  
    }  
    build(1,n,1);  
    int x,y,z,l,r;
	int opt; 
    for(int i=1;i<=m;++i) {
    	cin>>opt;
    	if(opt==1) {
    		scanf("%d%d%d",&l,&r,&x);  
       		update(1,n,1,l,r,1ll*x);  
        	mark_tag(1,1);  
		}else{
//			        mark_tag(1,1);  
			scanf("%d%d",&x,&y);
        	printf("%lld\n",query(1,n,1,x,y));  
        	mark_tag(1,1);
		}
        
    
        
    }
    return 0;
}
