#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
//-
int n,sn; 
const int N=1e6+100,SN=1e3+100;
int blk[N],lft[SN];
#define L(x) lft[blk[x]]
#define R(x) lft[blk[x]+1]-1
int tag[SN],num;
int b[SN],a[N];
void init(){
	sn=sqrt(n+1);
	num=n/sn+1;
	for(int i=1;i<=n;i++) blk[i]=((i-1)/sn)+1,b[blk[i]]+=a[i];	
	for(int i=1;i<=num;i++) lft[i]=(i-1)*sn+1;
	lft[num+1]=n+1;
} 
void push_down(int x) {
	for(int i=L(x);i<=R(x);i++) {
		a[i]+=tag[blk[i]];
	}
	tag[blk[x]]=0;
	return ;
}
void add(int x,int y,int k){
	if(blk[x]==blk[y]) {
		for(int i=x;i<=y;i++) {
			a[i]+=k;
		}
		tag[blk[x]]=0;
		b[blk[x]]+=k*(y-x+1); 
		return ;
	}
	for(int i=x;i<=R(x);i++) {
		a[i]+=k;
		b[blk[i]]+=k;
	}
	
	for(int i=blk[x]+1;i<=blk[y]-1;i++) {
		b[i]+=k*sn;
		tag[i]+=k; 
	}
	for(int i=L(y);i<=y;i++) {
		a[i]+=k;
		b[blk[i]]+=k;
	}
	return ;
} 
int query(int x,int y) {
	int res=0;
	if(blk[x]==blk[y]) {
		push_down(x);
		for(int i=x;i<=y;i++) res+=a[i];
		return res;
	}
	push_down(x);
	for(int i=x;i<=R(x);i++) res+=a[i];
	for(int i=blk[x]+1;i<=blk[y]-1;i++) res+=b[i];
	push_down(y);
	for(int i=L(y);i<=y;i++) res+=a[i];
	return res;
}
int t;
signed main(){
	//fil();
	int t=2;
	n=read();
	int m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	init();
	for(int i=1;i<=m;i++) {
		int opt=read(),l=read(),r=read();
		if(opt==1) add(l,r,read());
		else printf("%lld\n",query(l,r));
	}
	return 0;
}

