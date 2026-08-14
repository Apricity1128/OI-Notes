#include<bits/stdc++.h>
#define fo(a,i,b) for(register ll i=a;i<=b;++i)
#define Fo(a,i,b) for(register ll i=a;i>=b;--i)
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
#define read(x) scanf("%d",&x)
//#pragma GCC optimize(2)
typedef int ll;
using namespace std;
const ll N=5e5+5;
ll n,q;
//struct SGT1{ll l,r,sum;}tr[N<<2];
//inline void pushup(ll root){tr[root].sum=max(tr[root<<1].sum,tr[root<<1|1].sum;)}
struct SGT{ll l,r,sum,lc,rc,lazy;}tree[N<<2];
#define rt tree[root]
#define ls tree[root<<1]
#define rs tree[root<<1|1]
inline void pushup(ll root){
	rt.sum=ls.sum+rs.sum;
	if(!ls.sum) rt.lc=rs.lc;
	else rt.lc=ls.lc;
	if(!rs.sum) rt.rc=ls.rc;
	else rt.rc=rs.rc;
}
inline void build(ll root,ll l,ll r){
	rt.l=l,rt.r=r;
	if(l==r) return rt.sum=1,rt.lc=rt.rc=l,void();
	ll mid=l+r>>1;build(root<<1,l,mid),build(root<<1|1,mid+1,r);pushup(root); 
}
inline void pd(ll root){
	ll lazy=rt.lazy;if(!lazy) return;
	rt.lazy=0;ls.sum=ls.lc=ls.rc=0;rs.sum=rs.lc=rs.rc=0;
	ls.lazy=rs.lazy=1;
}
inline void upd(ll root,ll x,ll y){
	ll l=rt.l,r=rt.r;if(x<=l&&y>=r) return rt.sum=rt.lc=rt.rc=0,rt.lazy=1,void();
	ll mid=l+r>>1;pd(root);if(x<=mid) upd(root<<1,x,y);if(y>mid) upd(root<<1|1,x,y);pushup(root);
}
inline SGT ask(ll root,ll x,ll y){
	if(x>y) return {0,0,0,0,0,0};
	
	ll l=rt.l,r=rt.r;
	if(x<=l&&y>=r) return rt;
	ll mid=l+r>>1;pd(root);if(x>mid) return ask(root<<1|1,x,y);else if(y<=mid) return ask(root<<1,x,y);
	else{
		SGT a=ask(root<<1,x,y),b=ask(root<<1|1,x,y),c={0,0,0,0,0,0};
		c.sum=a.sum+b.sum;
		if(!a.sum) c.lc=b.lc;
		else c.lc=a.lc;
		if(!b.sum) c.rc=a.rc;
		else c.rc=b.rc;
		return c;
	}
}
vector<pair<ll,ll> > Q;
struct Question{ll t,x,y,opt;}Q1[N];
ll vis[N];
inline void solve_A(){
	fo(1,i,q){
		ll t=Q1[i].t,x=Q1[i].x,y=Q1[i].y,opt=Q1[i].opt;
		if(t==0)
		{
			if(!opt) upd(1,x,y);
			else{SGT now=ask(1,x,y);if(now.sum==1) vis[now.lc]=1;}
		}
		else
		{
			if(!ask(1,x,x).sum) printf("0\n");
			else if(vis[x]) printf("1\n");
			else printf("?\n");
		}
	}
}
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	read(n),read(q);build(1,1,n);
	ll FLAG=1; 
	ll cnt=0,flag0=0,flag1=1;
	fo(1,i,q){read(Q1[i].t),read(Q1[i].x);if(!Q1[i].t){read(Q1[i].y),read(Q1[i].opt);if(Q1[i].opt==1) flag0=1;else if(flag0) flag1=0;}}
	if(flag1){solve_A();return 0;}
	fo(1,i,q){
		ll t,x,y,opt;
		t=Q1[i].t;	
		if(t==0)
		{
			x=Q1[i].x,y=Q1[i].y,opt=Q1[i].opt;
			if(!opt) upd(1,x,y);
			else Q.insert(lower_bound(Q.begin(),Q.end(),make_pair(x,y)),{x,y});
			if(opt&&y-x+1>10) FLAG=0; 
		}
		else
		{
			x=Q1[i].x;
//			printf("111 %d\n",ask(1,x,x).sum);
			if(!ask(1,x,x).sum){printf("0\n");continue;}
			ll l=ask(1,1,x-1).rc,r=ask(1,x+1,n).lc;
			l++;if(!r) r=n;else r--;ll O=0;
			if(FLAG) l=max(l,x-10),r=min(r,x+10);
			vector<pair<ll,ll> > ::iterator it=lower_bound(Q.begin(),Q.end(),make_pair(l,O));
			ll flag=0;
			while(it!=Q.end()&&(*it).first<=x){
				if((*it).first>=l&&(*it).first<=x&&(*it).second>=x&&(*it).second<=r){flag=1;break;}
				it++;
			}
			if(flag) printf("1\n");
			else printf("?\n");
		}
	}
//	cout<<FLAG<<endl;
	return 0;
}
/*
6 9
0 4 5 0
1 5
1 6
0 4 6 1
1 6
0 2 5 1
0 2 2 0
1 3
1 2
*/ 
