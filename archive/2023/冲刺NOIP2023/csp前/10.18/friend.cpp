#include <bits/stdc++.h> 
#define ll long long  
#define int ll
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
const int N=1e5+100;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("maya.in","r",stdin);
	freopen("maya.out","w",stdout);
}
int a[N],n,m;    
struct SEG{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	struct data { 
	    int len;   
	    ll sum,add,sumh,tag,addh;  
	}s[N*6];             
	void pushup(int now) { 
	    s[now].sum=s[ls(now)].sum+s[rs(now)].sum;    
	    s[now].sumh=s[ls(now)].sumh+s[rs(now)].sumh;   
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
	        mark_add(ls(now),s[now].add); 
	        mark_add(rs(now),s[now].add);   
	        s[now].add=0; 
	    }  
	    if(s[now].addh) {  
	        mark_adh(ls(now),s[now].addh,1);  
	        mark_adh(rs(now),s[now].addh,1); 
	        s[now].addh=0; 
	    }  
	    if(s[now].tag) {   
	        mark_tag(ls(now),s[now].tag); 
	        mark_tag(rs(now),s[now].tag); 
	        s[now].tag=0;  
	    }
	}
	void build(int l,int r,int now) { 
	    s[now].len=r-l+1;     
	    if(l==r) { 
	        s[now].sum=0; 
	        s[now].sumh=0;  
	        return;
	    }
	    int mid=(l+r)>>1; 
	    build(l,mid,ls(now));
	    build(mid+1,r,rs(now));
	    pushup(now); 
	}
	void update(int l,int r,int now,int L,int R,int v) { 
	    if(l>=L&&r<=R) { 
	        mark_add(now,v);  
	        return; 
	    } 
	    pushdown(now); 
	    int mid=(l+r)>>1;  
	    if(L<=mid)  update(l,mid,ls(now),L,R,v); 
	    if(R>mid)   update(mid+1,r,rs(now),L,R,v);   
	    pushup(now); 
	}
	ll query(int l,int r,int now,int L,int R) {   
	    if(l>=L&&r<=R) { 
	        return s[now].sumh; 
	    } 
	    pushdown(now); 
	    int mid=(l+r)>>1;     
	    ll re=0;
	    if(L<=mid)  re+=query(l,mid,ls(now),L,R); 
	    if(R>mid)   re+=query(mid+1,r,rs(now),L,R);  
	    return re;  
	} 
	ll ask(int l,int r,int p,int x) {
		if(l==r) return s[p].sum;
		int mid=l+r>>1,res=0;
		pushdown(p);
		if(x<=mid) res+=ask(l,mid,ls(p),x);
		else res+=ask(mid+1,r,rs(p),x);
		return res;
	}	
}t[12];
struct node{
	int l,r,id;
}askk[N*20]; 
int ans[N*20];
bool cmp(node a,node b){
	if(a.r==b.r) return a.l<b.l;
	return a.r<b.r;
}
int s[12];
signed main() {   
	n=read(),m=read();
	int k=read();
	for(int i=1;i<=k;i++) s[i]=read();
    for(int i=1;i<=n;++i) { 
        a[i]=read();
    }  
    for(int i=0;i<10;i++) t[i].build(1,n,1);
    for(int i=1;i<=m;i++) {
    	int l=read(),r=read();
    	askk[i]=node{l,r,i};
	}
	sort(askk+1,askk+1+m,cmp);
	for(int i=1;i<=m;i++) {
		debug cout<<askk[i].l<<" "<<askk[i].r<<endl;
	}
	int pos=1;
	for(int i=1;i<=n;i++) {
//		for(int j=0;j<=9;j++) { //
			for(int kk=0;kk<=9;kk++) { //
				if((j|a[i])==kk) {
//					debug cout<<i<<" "<<j<<" "<<kk<<endl;
					//1...k
					//a[i]=5 or 2 = 7
					//f[7]+=f[2]
//					cout<<v<<endl;
					t[kk].update(1,n,1,1,i,1);
					
					t[kk].mark_tag(1,1);

					cout<<t[kk].query(1,n,1,i,1)<<endl;
					//1...
				}
			}
//		}
		while(askk[pos].r==i) {
			cout<<i<<"\n";
			for(int i=1;i<=k;i++) {
				ans[askk[pos].id]+=t[s[k]].query(1,n,1,askk[pos].l,askk[pos].r);
				cout<<ans[askk[pos].id]<<endl;
			}				
			pos++;
		}
	}
	for(int i=1;i<=m;i++) {
		printf("%lld\n",ans[i]);
	}
   
    return 0;
}
