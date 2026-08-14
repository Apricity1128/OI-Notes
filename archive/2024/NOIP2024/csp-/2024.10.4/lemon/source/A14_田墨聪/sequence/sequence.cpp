#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
#define ll long long
#define il inline
#define N 2000005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll n,a[N],ans=-0x3f3f3f3f3f3f3f3f;
int pre[N],nxt[N],st[N],top,bst[N];
il void init() {
	memset(pre,0,sizeof(pre));for(int i=1;i<=n;i++) nxt[i]=n+1;
	memset(bst,0,sizeof(bst));
	top=0;
	for(int i=n;i>=1;i--) {
		while(top>0&&a[st[top]]<a[i]) pre[st[top--]]=i;
		st[++top]=i;
	}top=0;
	for(int i=1;i<=n;i++) {
		while(top>0&&a[st[top]]>a[i]) nxt[st[top--]]=i;
		st[++top]=i;
	}
}
il void solve(int p) {
	if(nxt[p]==n+1) {bst[p]=p;return;}
	if(a[p]-a[bst[nxt[p]]]>a[p]-a[nxt[p]]) bst[p]=bst[nxt[p]];
	else if(a[p]-a[nxt[p]]>0) bst[p]=nxt[p];
	else bst[p]=p;
}
int main() {
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	init();
	for(int i=1;i<=n;i++) a[i]+=i;
	for(int i=n;i>=1;i--) solve(i);
	for(int i=1;i<=n;i++) ans=max(ans,a[i]-a[bst[i]]-1);
	for(int i=1;i<=n;i++) a[i]-=i;
	reverse(a+1,a+n+1);
	init();
	for(int i=1;i<=n;i++) a[i]+=i;
	for(int i=n;i>=1;i--) solve(i);
	for(int i=1;i<=n;i++) ans=max(ans,a[i]-a[bst[i]]-1);
	printf("%lld\n",ans);
	return 0;
}

