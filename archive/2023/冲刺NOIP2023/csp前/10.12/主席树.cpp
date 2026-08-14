#include <bits/stdc++.h>
#define ll long long
const int DEBUG=0;
#define debug if(DEBUG==1)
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
const int N=2e5+100;
struct SEG{
	int ls,rs,val;
}t[N*30]; 
#define ls(x) t[x].ls
#define rs(x) t[x].rs
inline void push_up(int p){
	t[p].val=t[ls(p)].val+t[rs(p)].val;
	return ;
}
#define MID int mid=l+r>>1;
int cnt;
int modify(int pre,int l,int r,int x) {
	int p=++cnt;
	t[p]=t[pre],t[p].val++;
	if(l==r) {
		return p;
	}
	MID;
	if(x<=mid) t[p].ls=modify(t[pre].ls,l,mid,x);
	else t[p].rs=modify(t[pre].rs,mid+1,r,x);
	push_up(p);
	return p;
}
int query(int p,int q,int l,int r,int k) {
	int x=t[ls(q)].val-t[ls(p)].val;
	if(l==r) return l;
	MID;
	if(k<=x) return query(ls(p),ls(q),l,mid,k);
	else return query(rs(p),rs(q),mid+1,r,k-x);
}
int a[N],b[N],rt[N];
int main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=a[i];
	sort(b+1,b+1+n);
	int cnt=unique(b+1,b+1+n)-b-1;
	for(int i=1;i<=n;i++) {
		int x=lower_bound(b+1,b+1+cnt,a[i])-b;
		rt[i]=modify(rt[i-1],1,cnt,x);
	}
	for(int i=1;i<=m;i++) {
		int l=read(),r=read(),k=read();
		debug cout<<rt[l-1]<<endl;
		debug cout<<rt[r]<<endl;
		printf("%d\n",b[query(rt[l-1],rt[r],1,cnt,k)]);
	}
	return 0;
}

