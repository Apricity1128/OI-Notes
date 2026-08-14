#include <bits/stdc++.h>
#define ll long long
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
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=5e4+500;
int a[N];
struct node{
	int l,r,id;
}ask[N];
int blk[N];int n,m; 
int ans,cnt[N];
void init(){
	int sn=sqrt(n+1);
	int num=n/sn+1;
	for(int i=1;i<=n;i++) blk[i]=(i-1)/sn+1;
}
bool cmp(node a,node b){
	if(blk[a.l]==blk[b.l]) {
	    if(blk[a.l]%2==1) return a.r<b.r;
	    else return a.r>b.r;
	}
	return blk[a.l]<blk[b.l];
}
void add(int x){
	ans+=cnt[a[x]];
	cnt[a[x]]++;
} 
void del(int x){
	cnt[a[x]]--;
	ans-=cnt[a[x]];
}
ll res[N],lens[N];
ll gcd(ll a,ll b){
	if(b==0) return a;
	return gcd(b,a%b);
}
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) {
		ask[i].l=read();
		ask[i].r=read();
		ask[i].id=i;
	}
	sort(ask+1,ask+1+m,cmp);
	int l=1,r=0;
	for(int i=1;i<=m;i++) {
		while(l>ask[i].l) add(--l);
		while(r<ask[i].r) add(++r);
		while(ask[i].l>l) del(l++);
		while(ask[i].r<r) del(r--); 
		res[ask[i].id]=ans;
		lens[ask[i].id]=(ask[i].r-ask[i].l+1);
	}
	for(int i=1;i<=m;i++) {
		ll len=lens[i],tot=len*(len-1)/2;
		ll d=gcd(tot,res[i]);
		if(res[i]) printf("%lld/%lld\n",res[i]/d,tot/d);
		else printf("0/1\n");
	}
	return 0;
}
