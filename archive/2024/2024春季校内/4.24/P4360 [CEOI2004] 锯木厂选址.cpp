#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("two5.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int N=2e5+5;
int f[N][22];
int r;
int cnt[N]={1},sum,a[N];
int n;
int t[N];
#define lowbit(x) (x&-x)
void add(int x,int k) {
	while(x<=n) t[x]+=k,x+=lowbit(x);
}
int l=1;
int query(int x) {
	int res=0;
	while(x) res+=t[x],x-=lowbit(x);
	return res;
}
int cost(int u,int v) {
	while(l>u) l--,sum+=query(n)-query(a[l]),add(a[l],1);	
	while(r<v) r++,sum+=query(a[r]-1),add(a[r],1);
	while(l<u) add(a[l],-1),sum-=(query(n)-query(a[l])),l++;
	while(r>v) add(a[r],-1),sum-=query(a[r]),r--;
	return sum;
}
void solve(int l,int r,int nl,int nr,int k) {
	int pos,val=1e15,mid=l+r>>1;
	for(int i=nl;i<=nr;i++) {
		if(i+1>mid) break;
		if(f[i][k-1]+cost(i+1,mid)<val) {
			pos=i;val=f[i][k-1]+cost(i+1,mid);
		}
	}
	f[mid][k]=val;
	if(l==r) return ;
	solve(l,mid,nl,pos,k);solve(mid+1,r,pos,nr,k); 
}
signed main(){
	n=read();int k=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) f[i][0]=1e15;
	f[0][0]=0;
	for(int i=1;i<=k;i++) {
		solve(1,n,0,n,i);
	}
	cout<<f[n][k]<<endl;
	return 0;
}


