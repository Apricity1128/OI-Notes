#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("permutation3.in","r",stdin);
	freopen("permutation.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define lowbit(x) (x&-x)
void add(int x,int k) {
	
}
int n;
const int N=3e5+5;
int a[N];
int rt[N];
struct tree{
	int ls,rs,val;
}t[N*32];
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid (l+r>>1)
void update(int pre,int *p,int l,int r,int x,int k ) {
	if(!p) p=++cnt;
	t[p].val=t[pre].val+1;
	if(l==r) {
		return ;
	}
	if(x<=mid) {
		t[p].rs=t[pre].rs;
		update(ls(pre),ls(p),l,mid,x,k);
	}
	else{
		ls(p)=ls(pre);
		update(rs(pre),rs(p),mid+1,x,k);
	}	
}
int query(int p,int q,int l,int r,int nl,int nr) {
	if(nl>nr) return 0;
	if(nl<=l&&r<=nr) {
		return t[q].val-t[p].val;
	}
	int ans=0;
	if(nl<=mid) ans+=query(ls(p),ls(q),l,mid,nl,nr);
	if(mid<nr) ans+=query(rs(p),rs(q),mid+1,r,nl,nr);
	return ans; 
}
int main() {
	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		qmax[i]=max(qmax[i-1],a[i]);
		update(rt[i-1],rt[i],1,n,a[i],1);
	}
	hmin[n+1]=1e9;
	for(int i=n;i>=1;i--) {
		hmin[i]=min(hmin[i+1],a[i]);
	}
	for(int i=1;i<=n;i++) {
		int ans=0;
		int add1=query(rt[0],rt[i-1],1,n,1,a[i]-1);
		ans+=add1;
		int pos=lower_bound(qmax+1,qmax+1+n,a[i])-qmax;
		int add2=0;
		if(pos<i) add2+=query(rt[pos],rt[i-1],1,n,1,a[i]-1);
		int pos2=min(i-1,pos-1),add3=0;
		if(hmin[i+1]<a[i]) {
			add2+=query(rt[0],rt[pos2],1,n,hmin[i+1]+1,n);
			int summ=pos2-query(rt[0],rt[pos2],1,n,hmin[i+1]+1,n);
			int pos3=lower_bound(qmax+1,qmax+1+n,hmin[i+1])-qmax;
			add3+=
		}
		
	}
	for(int i=1;i<=n;i++) {
		int ans=0,maxx=0,minn=1e9;
		for(int j=n;j>i;j--) minn=min(minn,a[j]);
		for(int j=1;j<i;j++) {
			maxx=max(maxx,a[j]);
			if(a[j]>a[i]) ans++;
			else if(a[j]<a[i]) {
				if(maxx>a[i]) ans+=2;
				else if(minn<a[i]&&minn<a[j]) ans+=2;
				else if(maxx>minn) ans+=3; 
			} 
		}
		minn=1e9;
		for(int j=n;j>i;j--) {
			minn=min(minn,a[j]);
			if(a[j]<a[i]) ans++;
			else if(a[j]>a[i]) {
				if(a[i]>minn) ans+=2;
				else if(maxx>a[j]) ans+=2;
				else if(minn<maxx) ans+=3;
			} 
		}
		cout<<ans<<" ";
	} 
	
	return 0;
}

