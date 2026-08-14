#include <bits/stdc++.h>
#define ll long long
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
const int N=5e5+500;
struct seg{
	struct tree{
		int ls,rs,val,tag;
		tree() {
			tag=-1;
		}
	}t[N*32];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
	}
	int cnt;
	inline void push_down(int p,int l,int r) {
		if(t[p].tag==-1) {
			return ;
		}
		if(!ls(p)) ls(p)=++cnt;
		if(!rs(p)) rs(p)=++cnt;
		t[ls(p)].tag=t[p].tag,t[rs(p)].tag=t[p].tag;
		if(t[p].tag==0) t[ls(p)].val=t[rs(p)].val=0;
		else t[ls(p)].val=mid-l+1,t[rs(p)].val=r-mid;
		t[p].tag=-1;
		return ;
	}
	void update(int &p,int l,int r,int nl,int nr,int k) {
		if(!p) p=++cnt;
		if(nl<=l&&r<=nr) {
			if(k==0) t[p].val=0,t[p].tag=0;
			else t[p].val=r-l+1,t[p].tag=1;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].val;
		}
		push_down(p,l,r);
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
}t; 
int n,m;
map<int,int>res[N];
int tt[N],p[N],cnt[N];
vector<int>vec[N];
int main(){
	//fil();
	n=read(),m=read();
	int W=1e9+2;
	for(int i=1;i<=m;i++) {
		tt[i]=read(),p[i]=read();
		cnt[p[i]]++;
		vec[p[i]].push_back(tt[i]);
	} 
	for(int i=1;i<=n;i++) sort(vec[i].begin(),vec[i].end());
	int B=100,rt=0;
	for(int i=1;i<=n;i++) {
		if(cnt[i]>=B) {
			for(int j=0;j<vec[i].size();j+=2) {
				t.update(rt,1,W,vec[i][j],vec[i][j+1]-1,1);
			} 
			for(int j=1;j<=n;j++) {
				if(j==i) continue;
				int ans=0;
				for(int k=0;k<vec[j].size();k+=2) {
					ans+=t.query(rt,1,W,vec[j][k],vec[j][k+1]-1);
				}
				res[i][j]=ans;
			}
			for(int j=0;j<vec[i].size();j+=2) {
				t.update(rt,1,W,vec[i][j],vec[i][j+1]-1,0);
			} 
		}
	}
	int q=read();
	while(q--) {
		int a=read(),b=read();
		if(cnt[a]>=B) {
			printf("%d\n",res[a][b]);
		}else if(cnt[b]>=B) {
			printf("%d\n",res[b][a]);
		}else{
			int ans=0;
			for(int j=0;j<vec[a].size();j+=2) t.update(rt,1,W,vec[a][j],vec[a][j+1]-1,1);
			for(int k=0;k<vec[b].size();k+=2) {
				ans+=t.query(rt,1,W,vec[b][k],vec[b][k+1]-1);
			}
			for(int j=0;j<vec[a].size();j+=2) t.update(rt,1,W,vec[a][j],vec[a][j+1]-1,0);
			printf("%d\n",ans);
		}
	}
	return 0;
}

