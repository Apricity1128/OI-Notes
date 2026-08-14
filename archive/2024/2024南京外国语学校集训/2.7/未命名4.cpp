#include <bits/stdc++.h>
using namespace std;
#define ull unsigned long long
#define mkp make_pair
#define pii pair<int,int>
#define fi first
#define se second
const int N=3e5+5;
int n,m;
struct point
{
	ull adda,addb,s,sa,sb,upd,h,ha,hb,ans,l;
}s[N*4];
ull ans[N],a[N],b[N];
inline void push_up(int u)
{
	s[u].s=s[u*2].s+s[u*2+1].s;
	s[u].sa=s[u*2].sa+s[u*2+1].sa;
	s[u].sb=s[u*2].sb+s[u*2+1].sb;
	s[u].ans=s[u*2].ans+s[u*2+1].ans;
}
inline void spread(int u,point v)
{
	s[u].ans+=s[u].s*v.upd+s[u].sa*v.hb+s[u].sb*v.ha+v.h*s[u].l;
	s[u].h+=s[u].adda*s[u].addb*v.upd+s[u].adda*v.hb+s[u].addb*v.ha+v.h;
	s[u].ha+=s[u].adda*v.upd+v.ha;
	s[u].hb+=s[u].addb*v.upd+v.hb;
	s[u].s+=s[u].sa*v.addb+s[u].sb*v.adda+v.addb*v.adda*s[u].l;
	s[u].sa+=v.adda*s[u].l;
	s[u].sb+=v.addb*s[u].l;
	s[u].upd+=v.upd;
	s[u].adda+=v.adda;
	s[u].addb+=v.addb;
}
inline void push_down(int u)
{
	spread(u*2,s[u]),spread(u*2+1,s[u]);
	s[u].h=0,s[u].ha=0,s[u].hb=0,s[u].upd=0,s[u].adda=0,s[u].addb=0;
}
void build(int u,int l,int r)
{
	s[u].l=r-l+1;
	if (l==r) return;
	int mid=(l+r)>>1;
	build(u*2,l,mid),build(u*2+1,mid+1,r);
}
void update(int u,int L,int R,int l,int r,ull x,int tp)
{
	if (l>r) return;
	if (l<=L&&R<=r) 
	{
		if (tp==0) spread(u,(point){x,0,0,0,0,0,0,0,0,0,R-L+1});
		else spread(u,(point){0,x,0,0,0,0,0,0,0,0,R-L+1});
		return;
	}
	push_down(u);
	int mid=(L+R)>>1;
	if (l<=mid) update(u*2,L,mid,l,r,x,tp);
	if (mid<r) update(u*2+1,mid+1,R,l,r,x,tp);
	push_up(u);
}
ull ask(int u,int L,int R,int l,int r)
{
	if (l<=L&&R<=r) return s[u].sb;
	int mid=(L+R)>>1;
	push_down(u);
	ull res=0;
	if (l<=mid) res+=ask(u*2,L,mid,l,r);
	if (mid<r) res+=ask(u*2+1,mid+1,R,l,r);
	return res;
}
vector<pii>t[N];
int sta[N],topa,stb[N],topb;
void fil(){
	freopen("match2.in","r",stdin);
//	freopen("array.out","w",stdout);
}
int main()
{
	fil();
//	ios_base::sync_with_stdio(false);
//	cin.tie(0);cout.tie(0);
	int T;
	cin >> T >> n;
	for (int i=1;i<=n;i++) cin >> a[i];
	for (int i=1;i<=n;i++) cin >> b[i];
	cin >> m;
	for (int i=1;i<=m;i++)
	{
		int l,r;
		cin >> l >> r;
		t[r].push_back(mkp(l,i));
	}
	build(1,1,n);
	topa=1,topb=1;
	a[0]=n+1,b[0]=n+1;
	for (int i=1;i<=n;i++)
	{
		while (a[sta[topa]]<a[i]) 
		{
			update(1,1,n,sta[topa-1]+1,sta[topa],-a[sta[topa]],0);
			topa--;
		}
		update(1,1,n,sta[topa]+1,i,a[i],0);
		sta[++topa]=i;
		while (b[stb[topb]]<b[i]) 
		{
			update(1,1,n,stb[topb-1]+1,stb[topb],-b[stb[topb]],1);
			topb--;
		}
		update(1,1,n,stb[topb]+1,i,b[i],1);
		stb[++topb]=i;
		spread(1,(point){0,0,0,0,0,1,0,0,0,0,0});
		for (auto j:t[i]) ans[j.se]=ask(1,1,n,j.fi,i);
	}
	for (int i=1;i<=m;i++) cout << ans[i] << '\n';
	return 0;
}
