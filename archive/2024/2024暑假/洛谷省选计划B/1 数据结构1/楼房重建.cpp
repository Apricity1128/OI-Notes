#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}const int N=1e5+505;
struct tree{
	int ans;
	double maxx,minn;
}t[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1) 
int qry(int p,double k,int l,int r) {
	if(l==r) {
		return k<t[p].maxx;
	}
	if(t[ls(p)].minn>k) {
		return t[p].ans;
	}
	else if(t[ls(p)].maxx>k) {
		return t[p].ans-t[ls(p)].ans+qry(ls(p),k,l,mid);
	} else{
		return qry(rs(p),k,mid+1,r);
	}
}
void push_up(int p,int l,int r) {
	t[p].ans=t[ls(p)].ans+qry(rs(p),t[ls(p)].maxx,mid+1,r);
	t[p].maxx=max(t[ls(p)].maxx,t[rs(p)].maxx);
	t[p].minn=min(t[ls(p)].minn,t[rs(p)].minn);	
}
void update(int p,int l,int r,int x,double k) {
	if(l==r) {
		t[p].maxx=t[p].minn=k;
		t[p].ans=1;
		return ;
	}
	if(x<=mid) update(ls(p),l,mid,x,k);
	else update(rs(p),mid+1,r,x,k);
	push_up(p,l,r); 
} 
int main(){
	//fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();
		double p=(double)y/(double)x;
		update(1,1,n,x,p);
		printf("%d\n",t[1].ans);
	}
	return 0;
}

