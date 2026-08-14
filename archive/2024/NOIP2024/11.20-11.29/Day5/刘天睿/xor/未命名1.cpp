#include <bits/stdc++.h>
#define int long long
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
}
const int N=5e5+50;
int tong[N];
struct seg{
	struct tree{
		int sum,val;
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1)
	void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
		t[p].sum=t[ls(p)].sum+t[rs(p)].sum;
	}
	void upd(int p,int l,int r,int x,int k,int typ) {
		if(l==r) {
			t[p].val+=k;t[p].sum+=typ;
			return ;
		}
		if(x<=mid) upd(ls(p),l,mid,x,k,typ);
		else upd(rs(p),mid+1,r,x,k,typ);
		push_up(p);
	}
	int qry(int p,int l,int r,int k) {
		if(l==r) {
			return (tong[l]*k);
		}
		if(t[rs(p)].sum>=k) return qry(rs(p),mid+1,r,k);
		else return qry(ls(p),l,mid,k-t[rs(p)].sum)+t[rs(p)].val;
	}
}t1,t2;
pii t[N];
signed main(){
	//fil();
	int x=read(),y=read(),z=read();
	int n=x+y+z,sum=0,tot=0;
	int ans=-1e15;
	for(int i=1;i<=n;i++) {
		int a=read(),b=read(),c=read();
		sum+=a;
		t[i]=pii(b-a,c-a);
		tong[++tot]=b-a;tong[++tot]=c-a;
	}
	sort(t+1,t+1+n,[](pii a,pii b) {
		return a.fi-a.se>b.fi-b.se;
	});
	sort(tong+1,tong+1+tot);
	tot=unique(tong+1,tong+1+tot)-tong-1;
	for(int i=1;i<=y;i++) {
		int pos=lower_bound(tong+1,tong+1+tot,t[i].fi)-tong;
		t1.upd(1,1,tot,pos,t[i].fi,1);
	}
	for(int i=y+1;i<=n;i++) {
		int pos=lower_bound(tong+1,tong+1+tot,t[i].se)-tong;
		t2.upd(1,1,tot,pos,t[i].se,1);
	}
	for(int i=y;i<=n-z;i++) {
		//qian i ,i+1....n
		ans=max(ans,t1.qry(1,1,tot,y)+t2.qry(1,1,tot,z));
		int pos1=lower_bound(tong+1,tong+1+tot,t[i+1].fi)-tong;
		int pos2=lower_bound(tong+1,tong+1+tot,t[i+1].se)-tong;
		t1.upd(1,1,tot,pos1,t[i+1].fi,1);
		t2.upd(1,1,tot,pos2,-t[i+1].se,-1);
	}
	cout<<sum+ans<<"\n";
	return 0;
}