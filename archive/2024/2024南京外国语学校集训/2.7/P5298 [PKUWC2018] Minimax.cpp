#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("minimax.in","r",stdin);
	freopen("minimax.out","w",stdout);
}
const int N=3e5+500;
const int mod=998244353;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;   
	if(b%2==1) s=s*a%mod;
	return s%mod; 
}
int P[N],v[N],b[N];
int n;
int tot;
int rt[N];
namespace seg{
	struct tree{
		int tag,val,ls,rs;
		tree() {
			tag=1;
		}
	}t[N*40];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	int cnt;
	void push_up(int p) {
		t[p].val=(t[ls(p)].val+t[rs(p)].val)%mod;
	}
	void push_down(int p,int l,int r) {
		t[ls(p)].tag*=t[p].tag;
		t[ls(p)].tag%=mod;
		t[rs(p)].tag*=t[p].tag;
		t[rs(p)].tag%=mod;
		t[ls(p)].val*=t[p].tag;
		t[ls(p)].val%=mod;
		t[rs(p)].val*=t[p].tag;
		t[rs(p)].val%=mod;
		t[p].tag=1;
		return ;
	}
	void update(int &p,int l,int r,int x,int k) {
		p=++cnt;
		if(l==r) {
			t[p].val=k;
			return ;
		}
		push_down(p,l,r);
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl>nr) return 0;
		if(nl<=l&&r<=nr) {
			return t[p].val%mod;
		}
		push_down(p,l,r);
		int ans=0;
		if(nl<=mid) ans=(ans+query(ls(p),l,mid,nl,nr))%mod;
		if(mid<nr) ans=(ans+query(rs(p),mid+1,r,nl,nr))%mod;
		return ans%mod;
	}
	void modify(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			t[p].tag*=k;t[p].tag%=mod;
			t[p].val*=k;t[p].val%=mod;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) modify(ls(p),l,mid,nl,nr,k);
		if(mid<nr) modify(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	void merge(int &o,int p,int q,int l,int r,int id,int sumll,int sumlr,int sumrl,int sumrr) {
		o=++cnt;
		push_down(p,l,r);
		push_down(q,l,r);
		if(!t[p].val||!t[q].val) {
			if(!t[p].val) {
				swap(sumlr,sumrr); 
				swap(sumll,sumrl);
				swap(p,q);
			}
			t[o]=t[p];
			int timetag=(P[id]*sumrl%mod+(1-P[id]+mod)%mod*sumrr%mod)%mod;
			t[o].tag*=timetag;
			t[o].tag%=mod;
			t[o].val*=timetag;
			t[o].val%=mod;
			return ;
		}
		merge(ls(o),ls(p),ls(q),l,mid,id,sumll,(sumlr+t[rs(p)].val)%mod,sumrl,(sumrr+t[rs(q)].val)%mod);
		merge(rs(o),rs(p),rs(q),mid+1,r,id,(sumll+t[ls(p)].val)%mod,sumlr,(sumrl+t[ls(q)].val)%mod,sumrr);
		push_up(o);
	} 	
	
}
int son[N];
using namespace seg;
vector<int>s[N];
void dfs(int x) {
//	cout<<x<<endl;
	if(!son[x]) return ;
	if(s[x].size()==1) {
		dfs(s[x][0]);
		rt[x]=rt[s[x][0]];
		return ;
	}
	dfs(s[x][0]);dfs(s[x][1]);
	merge(rt[x],rt[s[x][0]],rt[s[x][1]],1,tot,x,0,0,0,0);	
}
signed main(){
	int cnt=0;
	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		int x=read();s[x].push_back(i);son[x]++;
	}
	for(int i=1;i<=n;i++) {
		if(!son[i]) {
			v[i]=read();
			b[++cnt]=v[i];
		}else{
			P[i]=read()*ksm(10000,mod-2)%mod;
		}	
	}
	sort(b+1,b+1+cnt);
	tot=unique(b+1,b+1+cnt)-b-1;
	for(int i=1;i<=n;i++) {
		if(!son[i]) {
			v[i]=lower_bound(b+1,b+1+tot,v[i])-b;
			update(rt[i],1,tot,v[i],1);
		} 
	}
	dfs(1); 
	int ans=0;
	for(int i=1;i<=tot;i++) {
		int x=query(rt[1],1,tot,i,i)%mod;
		x=x*x%mod;
		ans=(ans+(i*b[i]%mod*x%mod)%mod)%mod;
		ans%=mod;
	}
	cout<<ans%mod;
	return 0;
}

