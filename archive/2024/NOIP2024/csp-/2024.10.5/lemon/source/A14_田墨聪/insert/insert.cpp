#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
#define ll long long
#define il inline
#define N 5000005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') {f=-1;} c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll n,m,a[N],A;
ll maxn[N][2],ex_maxn[N],ans;
ll que[N],head,tail;
int main() {
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout); 
	n=read(),m=read(),A=read();
	for(int i=1;i<=n;i++) a[i]=read();
	head=1,tail=1,que[1]=1,maxn[1][0]=a[1];
	for(int i=2;i<=n;i++) {
		while(head<=tail&&que[head]+m<=i) ++head;
		while(head<=tail&&a[i]>a[que[tail]]) --tail;
		que[++tail]=i;maxn[i][0]=a[que[head]];
	}
	for(int i=1;i<=n-m+1;i++) maxn[i][1]=maxn[i+m-1][0];
	maxn[m-1][0]=0;for(int i=m;i<=n;i++) maxn[i][0]+=maxn[i-1][0];
	for(int i=n-m+1;i>=1;i--) maxn[i][1]+=maxn[i+1][1];
	head=1,tail=0,que[1]=1,ex_maxn[1]=a[1];
	for(int i=1;i<=n;i++) {
		while(head<=tail&&que[head]+m-1<=i) ++head;
		while(head<=tail&&a[i]>a[que[tail]]) --tail;
		que[++tail]=i;ex_maxn[i]=a[que[head]];
	}
	if(m==1) {
		for(int i=1;i<=n;i++) ex_maxn[i]=A;
		for(int i=1;i<=n;i++) ex_maxn[i]+=ex_maxn[i-1];
	}
	else {
		for(int i=m-1;i<=n;i++) ex_maxn[i]=max(ex_maxn[i],1ll*A);
		for(int i=1;i<=m-2;i++) ex_maxn[i]=0;
		for(int i=m-1;i<=n;i++) ex_maxn[i]+=ex_maxn[i-1];
	}
	ll tmp=0,cut=0;
	for(ll i=1;i<=n;i++) {
		ans=max(ans,(i>=m?maxn[i][0]:0)+(i+1<=n-m+1?maxn[i+1][1]:0)+(ex_maxn[min(i+m-1,n)]-ex_maxn[max(i,m-1)-1]));
		if(ans>tmp) cut=i;
		tmp=ans;
	}
	printf("%lld\n",max(ans,ex_maxn[m-1]+maxn[n][0]));
	return 0;
}

